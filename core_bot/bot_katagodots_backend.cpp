#include "bot_katagodots_backend.h"

#include "app_defines.h"
#include "common_io.h"

#include "data_bot_battle_rules.h"
#include "data_bot_dot.h"
#include "data_bot_start_position.h"

#include <QDir>
#include <QFile>
#include <QDebug>

#define DEBUG( debug ) qDebug ().noquote () << "katagodots ::" << debug
#define WARNING( debug ) qWarning ().noquote () << "katagodots ::" << debug

bot_katagodots_backend::bot_katagodots_backend ( const QString& app_dir,
                                                 const QString& data_dir,
                                                 const QString& logs_dir,
                                                 QObject* parent )
    : bot_engine_backend ( parent )
    , m_katagodots_dir ( app_dir + QDir::separator () + "katagodots" )
    , m_logs_dir ( logs_dir )
    , m_config_file_path ( data_dir + QDir::separator () + "katagodots.cfg" )
{
    m_process = std::unique_ptr < QProcess > ( new QProcess () );

    connect ( m_process.get (), &QProcess::started, this, &bot_katagodots_backend::do_started );
    connect ( m_process.get (), &QProcess::finished, this, &bot_katagodots_backend::do_finished );
    connect ( m_process.get (), &QProcess::errorOccurred, this, &bot_katagodots_backend::do_error );
    connect ( m_process.get (), &QProcess::readyReadStandardOutput, this, &bot_katagodots_backend::do_ready_read_stdout );
    connect ( m_process.get (), &QProcess::readyReadStandardError, this, &bot_katagodots_backend::do_ready_read_stderr );

    // SeparateChannels keeps KataGo stderr diagnostics from corrupting stdout GTP responses.
    m_process->setProcessChannelMode ( QProcess::SeparateChannels );
    m_process->setInputChannelMode ( QProcess::ManagedInputChannel );
}

bot_katagodots_backend::~bot_katagodots_backend ()
{
    stop_engine ();
}

// --------------------------------------------------------------------------------------------------------------------

data_katagodots_config bot_katagodots_backend::get_config () const
{
    return m_config;
}

void bot_katagodots_backend::load_config ()
{
    m_config.load_from ( common_io::read_file_data ( m_config_file_path ) );
}

void bot_katagodots_backend::save_config ( const data_katagodots_config& config )
{
    m_config = config;

    QByteArray file_data = common_io::read_file_data ( m_config_file_path );
    m_config.replace_values ( file_data );

    common_io::save_file_data ( m_config_file_path, file_data );
}

bool bot_katagodots_backend::needs_restart_on_board_size ( int width, int height )
{
    load_config ();
    return m_config.default_board_x_size != width || m_config.default_board_y_size != height;
}

void bot_katagodots_backend::apply_default_board_size ( int width, int height )
{
    load_config ();

    if ( m_config.default_board_x_size != width || m_config.default_board_y_size != height )
    {
        m_config.default_board_x_size = width;
        m_config.default_board_y_size = height;
        save_config ( m_config );
    }
}

// --------------------------------------------------------------------------------------------------------------------

void bot_katagodots_backend::start_engine ( const QString& /*model_name*/, const QString& model_file_path )
{
    stop_engine ();

    m_is_ready = false;
    m_stdout_buffer.clear ();
    m_current_command_sent.clear ();
    clear_commands ();
    lock ();

    if ( !QFile ( model_file_path ).exists () )
    {
        WARNING ( QString ( "does not exist: %1" ).arg ( model_file_path ) );
        return;
    }

    if ( !QFile ( m_config_file_path ).exists () )
    {
        WARNING ( QString ( "does not exist: %1" ).arg ( m_config_file_path ) );
        return;
    }

    QString file_path = m_katagodots_dir + QDir::separator () + "katago.exe";
    QStringList args = QStringList ()
        << "gtp"
        << "-model" << model_file_path
        << "-config" << m_config_file_path;

    if ( !QFile ( file_path ).exists () )
    {
        WARNING ( QString ( "does not exist: %1" ).arg ( file_path ) );
        return;
    }

    DEBUG ( QString ( "start %1 %2" ).arg ( file_path, args.join ( ' ' ) ) );
    DEBUG ( QString ( "working directory: %1" ).arg ( m_logs_dir ) );

    m_process->setWorkingDirectory ( m_logs_dir );
    m_process->start ( file_path, args );

    if ( !m_process->waitForStarted () )
    {
        WARNING ( "not started" );
        return;
    }
}

void bot_katagodots_backend::stop_engine ()
{
    clear_commands ();
    m_current_command_sent.clear ();
    m_stdout_buffer.clear ();

    if ( m_process && m_process->state () != QProcess::ProcessState::NotRunning )
    {
        unlock ();
        m_process->write ( "quit\n" );
        m_process->waitForBytesWritten ( 3000 );

        if ( !m_process->waitForFinished ( 3000 ) )
        {
            m_process->kill ();
            m_process->waitForFinished ();
        }
    }

    m_is_ready = false;
    unlock ();
}

void bot_katagodots_backend::set_battle_rules ( const data_bot_battle_rules& battle_rules )
{
    send_text ( QString ( "boardsize %1:%2" ).arg ( battle_rules.size_width ).arg ( battle_rules.size_height ), true );
    send_text ( QString ( "kata-set-rules notago" ), true );
    send_text ( QString ( "kata-set-rule dotsCaptureEmptyBase %1" ).arg ( battle_rules.use_capture_empty ? "true" : "false" ), true );
    send_text ( QString ( "kata-set-rule suicide %1" ).arg ( battle_rules.use_capture_empty ? "false" : "true" ), true );
    send_text ( QString ( "komi %1" ).arg ( battle_rules.use_no_draw ? "0.5" : "0" ), true );
}

void bot_katagodots_backend::set_start_position ( const data_bot_start_position& start_position )
{
    QString positions;

    for ( const data_bot_dot& dot : start_position.dots )
        positions += get_player_position ( dot ) + " ";

    send_text ( QString ( "set_position %1" ).arg ( positions ), true );
}

void bot_katagodots_backend::show_board ()
{
    send_text ( QString ( "showboard" ), true );
}

void bot_katagodots_backend::set_move ( const data_bot_dot& dot )
{
    send_text ( QString ( "play %1" ).arg ( get_player_position ( dot ) ), true );
}

void bot_katagodots_backend::gen_move ( const data_bot_dot& dot )
{
    send_text ( QString ( "genmove %1" ).arg ( get_player_team ( dot ) ), true );
}

void bot_katagodots_backend::undo ()
{
    send_text ( QString ( "undo" ), true );
}

// --------------------------------------------------------------------------------------------------------------------

void bot_katagodots_backend::do_started ()
{
    DEBUG ( "started" );
}

void bot_katagodots_backend::do_finished ()
{
    DEBUG ( "finished" );

    m_is_ready = false;
    m_current_command_sent.clear ();
    m_stdout_buffer.clear ();
    clear_commands ();
    unlock ();

    Q_EMIT on_ready_changed ( false );
}

void bot_katagodots_backend::do_error ( QProcess::ProcessError error )
{
    WARNING ( "error" << error );

    m_is_ready = false;
    Q_EMIT on_ready_changed ( false );
    Q_EMIT on_error ();
}

void bot_katagodots_backend::do_ready_read_stderr ()
{
    QString message = QString::fromUtf8 ( m_process->readAllStandardError () );

    if ( message.isEmpty () )
        return;

    QString debug_message = message;
    debug_message.replace ( "\r\n", "\nkatago | " );
    qDebug ().noquote () << "katago | " + debug_message;

    if ( !m_is_ready && message.contains ( "GTP ready, beginning main protocol loop" ) )
    {
        DEBUG ( "is ready to play" );

        m_is_ready = true;
        unlock ();

        send_text ( QString ( "list_commands" ), true );
        send_text ( QString ( "info" ), true );

        Q_EMIT on_ready_changed ( true );
    }
}

void bot_katagodots_backend::do_ready_read_stdout ()
{
    QString chunk = QString::fromUtf8 ( m_process->readAllStandardOutput () );

    if ( chunk.isEmpty () )
        return;

    QString debug_message = chunk;
    debug_message.replace ( "\r\n", "\nkatago | " );
    qDebug ().noquote () << "katago | " + debug_message;

    // Normalize line endings and split complete GTP responses terminated by a blank line ("\n\n").
    chunk.replace ( "\r\n", "\n" );
    m_stdout_buffer.append ( chunk );

    // Also allow ready banner on stdout (e.g., if a wrapper writes it to stdout).
    if ( !m_is_ready && m_stdout_buffer.contains ( "GTP ready, beginning main protocol loop" ) )
    {
        DEBUG ( "is ready to play" );
        int banner_end = m_stdout_buffer.indexOf ( "GTP ready, beginning main protocol loop" );
        int nl = m_stdout_buffer.indexOf ( '\n', banner_end );
        if ( nl >= 0 )
            m_stdout_buffer.remove ( 0, nl + 1 );
        else
            m_stdout_buffer.clear ();

        m_is_ready = true;
        unlock ();

        send_text ( QString ( "list_commands" ), true );
        send_text ( QString ( "info" ), true );

        Q_EMIT on_ready_changed ( true );
    }

    int sep = m_stdout_buffer.indexOf ( "\n\n" );
    while ( sep != -1 )
    {
        QString response = m_stdout_buffer.left ( sep ).trimmed ();
        m_stdout_buffer.remove ( 0, sep + 2 );

        if ( !response.isEmpty () )
            process_gtp_response ( response );

        sep = m_stdout_buffer.indexOf ( "\n\n" );
    }
}

void bot_katagodots_backend::process_gtp_response ( const QString& raw_response )
{
    auto unlock_and_send_next = [ this ] ()
    {
        m_current_command_sent.clear ();
        unlock ();
        send_next ();
    };

    const bool is_ok = raw_response.startsWith ( '=' );
    const bool is_err = raw_response.startsWith ( '?' );

    if ( !is_ok && !is_err )
        return;

    QString body = raw_response.mid ( 1 ).trimmed ();

    if ( m_current_command_sent == "info" )
    {
        QString info_html;

        if ( is_ok )
        {
            QStringList data = body.split ( ',' );

            if ( data.count () == 9 )
            {
                info_html = QString ( "Powered by <b>%1</b> <b>%2</b>, Size: <b>%6</b>x<b>%7</b><br>Model: <b>%9</b>" )
                    .arg (
                        data [ 0 ],
                        data [ 1 ],
                        data [ 2 ],
                        data [ 3 ],
                        data [ 4 ],
                        data [ 5 ],
                        data [ 6 ],
                        data [ 7 ],
                        data [ 8 ] );
            }
        }

        Q_EMIT on_info_changed ( info_html );
        unlock_and_send_next ();
    }
    else if ( m_current_command_sent == "genmove" )
    {
        if ( is_ok )
        {
            if ( body.contains ( '-' ) )
            {
                QStringList coords = body.split ( '-' );

                if ( coords.count () == 2 )
                    Q_EMIT on_move_generated ( coords [ 0 ].toInt (), coords [ 1 ].toInt () );
                else
                    WARNING ( "do_gen_move - return coords error:" << body );
            }
            else if ( body.contains ( "resign", Qt::CaseInsensitive ) )
            {
                Q_EMIT on_resign_generated ();
            }
            else if ( body.contains ( "ground", Qt::CaseInsensitive ) )
            {
                Q_EMIT on_ground_generated ();
            }
            else
            {
                WARNING ( "do_gen_move - unexpected response:" << body );
            }
        }
        else
        {
            WARNING ( "genmove failed:" << body );
        }

        unlock_and_send_next ();
    }
    else if ( m_current_command_sent == "showboard" )
    {
        if ( is_ok || is_err )
            unlock_and_send_next ();
    }
    else if ( !m_current_command_sent.isEmpty () )
    {
        if ( is_err )
            WARNING ( m_current_command_sent << "returned error:" << body );

        unlock_and_send_next ();
    }
}

// --------------------------------------------------------------------------------------------------------------------

QString bot_katagodots_backend::get_player_position ( const data_bot_dot& dot ) const
{
    return QString ( "%1 %2-%3" ).arg ( get_player_team ( dot ) ).arg ( dot.I ).arg ( dot.J );
}

QString bot_katagodots_backend::get_player_team ( const data_bot_dot& dot ) const
{
    if ( dot.team_id == 1 )
        return QString ( "P1" );

    if ( dot.team_id == 2 )
        return QString ( "P2" );

    return "";
}

void bot_katagodots_backend::send_text ( const QString& text, bool to_lock )
{
    if ( text.isEmpty () )
        return;

    if ( is_locked () )
    {
        m_commands.push ( std::make_pair ( text, to_lock ) );
        return;
    }

    if ( !m_process || m_process->state () != QProcess::Running )
    {
        WARNING ( "process not running, dropping command:" << text );
        return;
    }

    if ( to_lock )
        lock ();

    if ( text.contains ( ' ' ) )
        m_current_command_sent = text.left ( text.indexOf ( ' ' ) );
    else
        m_current_command_sent = text;

    qDebug ().noquote () << "katago | " + text;

    m_process->write ( ( text + "\n" ).toLatin1 () );

    if ( !is_locked () )
        send_next ();
}

void bot_katagodots_backend::lock ()
{
    m_is_locked = true;
}

void bot_katagodots_backend::unlock ()
{
    m_is_locked = false;
}

bool bot_katagodots_backend::is_locked () const
{
    return m_is_locked;
}

void bot_katagodots_backend::send_next ()
{
    if ( m_commands.empty () )
        return;

    std::pair < QString, bool > command = m_commands.front ();
    m_commands.pop ();

    send_text ( command.first, command.second );
}

void bot_katagodots_backend::clear_commands ()
{
    std::queue < std::pair < QString, bool > > empty;
    std::swap ( m_commands, empty );
}
