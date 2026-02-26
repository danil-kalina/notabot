
#include "bot_katagodots_manager.h"

#include "app_defines.h"
#include "common_io.h"

#include "core.h"
#include "path_manager.h"

#include "data_bot_battle_rules.h"
#include "data_bot_start_position.h"

#ifdef Q_OS_WIN
// #include <qt_windows.h>
#endif

#include <QTimer>
#include <QDir>
#include <QMutex>
#include <QDebug>

#define DEBUG( debug ) qDebug ().noquote () << "katagodots ::" << debug
#define WARNING( debug ) qWarning ().noquote () << "katagodots ::" << debug

bot_katagodots_manager::bot_katagodots_manager ()
    : QThread ()
{
    app_defines::log_init ( this );

    m_mutex_lock_data = std::unique_ptr < QMutex > ( new QMutex () );

    moveToThread ( this );

    start ();

    init ();
    restart ();
}

bot_katagodots_manager::~bot_katagodots_manager ()
{
    app_defines::log_destroy ( this );

    quit ();
    wait ();
}

bool bot_katagodots_manager::is_ready_to_play () const
{
    QMutexLocker locker ( m_mutex_lock_data.get () );
    return m_is_ready_to_play;
}

data_katagodots_config bot_katagodots_manager::get_config () const
{
    QMutexLocker locker ( m_mutex_lock_data.get () );
    return m_config;
}

void bot_katagodots_manager::save_config ( data_katagodots_config& config )
{
    QMetaObject::invokeMethod ( this, "do_save_config", Qt::BlockingQueuedConnection, Q_ARG ( data_katagodots_config, config ) );
}

void bot_katagodots_manager::load_config ()
{
    QMetaObject::invokeMethod ( this, "do_load_config", Qt::BlockingQueuedConnection );
}

void bot_katagodots_manager::restart ()
{
    QMetaObject::invokeMethod ( this, "do_restart", Qt::BlockingQueuedConnection );
}

void bot_katagodots_manager::set_battle_rules ( const data_bot_battle_rules& battle_rules )
{
    QMetaObject::invokeMethod ( this, "do_set_battle_rules", Qt::BlockingQueuedConnection, Q_ARG ( data_bot_battle_rules, battle_rules ) );
}

void bot_katagodots_manager::set_start_position ( const data_bot_start_position& start_position )
{
    QMetaObject::invokeMethod ( this, "do_set_start_position", Qt::BlockingQueuedConnection, Q_ARG ( data_bot_start_position, start_position ) );
}

void bot_katagodots_manager::show_board ()
{
    QMetaObject::invokeMethod ( this, "do_show_board", Qt::BlockingQueuedConnection );
}

void bot_katagodots_manager::set_move ( const data_bot_dot& dot )
{
    QMetaObject::invokeMethod ( this, "do_set_move", Qt::BlockingQueuedConnection, Q_ARG ( data_bot_dot, dot ) );
}

void bot_katagodots_manager::gen_move ( const data_bot_dot& dot )
{
    QMetaObject::invokeMethod ( this, "do_gen_move", Qt::BlockingQueuedConnection, Q_ARG ( data_bot_dot, dot ) );
}

void bot_katagodots_manager::undo ()
{
    QMetaObject::invokeMethod ( this, "do_undo", Qt::BlockingQueuedConnection );
}

// --------------------------------------------------------------------------------------------------------------------

void bot_katagodots_manager::init ()
{
    connect ( this, &QThread::finished, this, [ this ] () { force_stop (); } );

    QString app_path = core::paths ()->app_dir;
    QString katagodots_path = core::paths ()->app_dir + QDir::separator () + "katagodots";

    QMetaObject::invokeMethod ( this, "do_init", Qt::BlockingQueuedConnection, Q_ARG ( QString, app_path ), Q_ARG ( QString, katagodots_path ) );
}

// --------------------------------------------------------------------------------------------------------------------

void bot_katagodots_manager::do_init ( const QString& app_path, const QString& katagodots_path )
{
    m_app_path = app_path;
    m_katagodots_path = katagodots_path;
    m_model_file_path = app_path + QDir::separator () + "model.bin.gz";
    m_config_file_path = app_path + QDir::separator () + "config.cfg";

    m_process = std::unique_ptr < QProcess > ( new QProcess () );

    connect ( m_process.get (), &QProcess::started, this, &bot_katagodots_manager::do_started );
    connect ( m_process.get (), &QProcess::finished, this, &bot_katagodots_manager::do_finished );
    connect ( m_process.get (), &QProcess::errorOccurred, this, &bot_katagodots_manager::do_error );
    connect ( m_process.get (), &QProcess::readyRead, this, &bot_katagodots_manager::do_ready_read );

#ifdef Q_OS_WIN
    // m_process->setCreateProcessArgumentsModifier ( [] (QProcess::CreateProcessArguments *args )
    // {
    //     args->flags |= CREATE_NEW_CONSOLE;
    //     args->startupInfo->dwFlags &= ~STARTF_USESTDHANDLES;
    //     args->startupInfo->dwFlags |= STARTF_USEFILLATTRIBUTE;
    //     args->startupInfo->dwFillAttribute = BACKGROUND_BLUE | FOREGROUND_RED
    //                                        | FOREGROUND_INTENSITY;
    // });
#endif

    m_process->setProcessChannelMode ( QProcess::MergedChannels );
    m_process->setInputChannelMode ( QProcess::ManagedInputChannel );
}

void bot_katagodots_manager::do_save_config ( const data_katagodots_config& config )
{
    QMutexLocker locker ( m_mutex_lock_data.get () );
    m_config = config;

    QByteArray file_data = common_io::read_file_data ( m_config_file_path );
    m_config.replace_values ( file_data );

    common_io::save_file_data ( m_config_file_path, file_data );
}

void bot_katagodots_manager::do_load_config ()
{
    QMutexLocker locker ( m_mutex_lock_data.get () );
    m_config.load_from ( common_io::read_file_data ( m_config_file_path ) );
}

void bot_katagodots_manager::do_restart ()
{
    QString katago_file_name = "katago.exe";
    QString file_path = m_katagodots_path + QDir::separator () + katago_file_name;

    DEBUG ( QString ( "start %1" ).arg ( file_path ) );

    force_stop ();

    lock ();

    m_process->start ( file_path,
        QStringList ()
            << "gtp"
            << "-model" << m_model_file_path
            << "-config" << m_config_file_path );

    if ( !m_process->waitForStarted () )
    {
        WARNING ( "not started" );
        return;
    }
}

void bot_katagodots_manager::do_set_battle_rules ( const data_bot_battle_rules& battle_rules )
{
    send_text ( QString ( "boardsize %1:%2" ).arg ( battle_rules.size_width ).arg ( battle_rules.size_height ), true /*to_lock*/ );
    send_text ( QString ( "kata-set-rule dotsCaptureEmptyBase %1" ).arg ( battle_rules.use_capture_empty ? "true" : "false" ), true /*to_lock*/ );
    send_text ( QString ( "kata-set-rule suicide %1" ).arg ( battle_rules.use_capture_empty ? "false" : "true" ), true /*to_lock*/ );
    send_text ( QString ( "komi %1" ).arg ( battle_rules.use_no_draw ? "0.5" : "0" ), true /*to_lock*/ );
}

void bot_katagodots_manager::do_set_start_position ( const data_bot_start_position& start_position )
{
    QString positions;

    for ( const data_bot_dot& dot : start_position.dots )
        positions += get_player_position ( dot ) + " ";

    send_text ( QString ( "set_position %1" ).arg ( positions ), false /*to_lock*/ );
}

void bot_katagodots_manager::do_show_board ()
{
    send_text ( QString ( "showboard" ), true /*to_lock*/ );
}

void bot_katagodots_manager::do_set_move ( const data_bot_dot& dot )
{
    send_text ( QString ( "play %1" ).arg ( get_player_position ( dot ) ) );
}

void bot_katagodots_manager::do_gen_move ( const data_bot_dot& dot )
{
    send_text ( QString ( "genmove %1" ).arg ( get_player_team ( dot ) ), true /*to_lock*/ );
}

void bot_katagodots_manager::do_undo ()
{
    send_text ( QString ( "undo" ) );
}

// --------------------------------------------------------------------------------------------------------------------

void bot_katagodots_manager::do_started ()
{
    DEBUG ( "started" );
}

void bot_katagodots_manager::do_finished ()
{
    DEBUG ( "finished" );

    QMutexLocker locker ( m_mutex_lock_data.get () );
    m_is_ready_to_play = false;
    clear_commands ();
    unlock ();

    Q_EMIT on_ready_to_play_changed ();
}

void bot_katagodots_manager::do_error ( QProcess::ProcessError error )
{
    WARNING ( "error" << error );

    QMutexLocker locker ( m_mutex_lock_data.get () );
    m_is_ready_to_play = false;

    Q_EMIT on_ready_to_play_changed ();
}

void bot_katagodots_manager::do_ready_read ()
{
    QString message = m_process->readAllStandardOutput ();

    if ( message.isEmpty () )
        return;

    auto unlock_and_send_next = [ this ] ()
    {
        unlock ();
        send_next ();
    };

    QString debug_message = message;

    debug_message.replace ( "\r\n", "\r\n< " );

    qDebug ().noquote () << "<" << debug_message;

    if ( message.contains ( "GTP ready, beginning main protocol loop" ) )
    {
        DEBUG ( "is ready to play" );

        QMutexLocker locker ( m_mutex_lock_data.get () );
        m_is_ready_to_play = true;

        unlock_and_send_next ();

        Q_EMIT on_ready_to_play_changed ();
    }

    else if ( m_current_command_sent == "kata-set-rule" || m_current_command_sent == "komi" || m_current_command_sent == "set_position" || m_current_command_sent == "boardsize" )
    {
        if ( message.contains ( "=" ) )
        {
            m_current_command_sent.clear ();
            unlock_and_send_next ();
        }
    }

    else if ( m_current_command_sent == "boardsize" )
    {
        if ( message.contains ( "?" ) )
        {
            m_current_command_sent.clear ();
            unlock_and_send_next ();
        }
    }

    else if ( m_current_command_sent == "showboard" )
    {
        if ( message.contains ( "Next player:" ) )
        {
            m_current_command_sent.clear ();
            unlock_and_send_next ();
        }
    }

    else if ( m_current_command_sent == "genmove" )
    {
        m_current_command_sent.clear ();

        message = message.replace ( "\r\n", "" );

        if ( message.contains ( "=" ) && message.contains ( "-" ) )
        {
            message = message.replace ( "= ", "" );

            QStringList coords = message.split ( '-' );

            if ( coords.count () != 2 )
            {
                WARNING ( "do_gen_move - return coords error" );
                return;
            }

            Q_EMIT on_move_generated ( coords [ 0 ].toInt (), coords [ 1 ].toInt () );
            unlock_and_send_next ();
        }
        else if ( message.contains ( "resign" ) )
        {
            Q_EMIT on_resign_generated ();
            unlock_and_send_next ();
        }
        else if ( message.contains ( "ground" ) )
        {
            Q_EMIT on_ground_generated ();
            unlock_and_send_next ();
        }
    }
}

// --------------------------------------------------------------------------------------------------------------------

QString bot_katagodots_manager::get_player_position ( const data_bot_dot& dot )
{
    return QString ( "%1 %2-%3" ).arg ( get_player_team ( dot ) ).arg ( dot.I ).arg ( dot.J );
}

QString bot_katagodots_manager::get_player_team ( const data_bot_dot& dot )
{
    if ( dot.team_id == 1 )
        return QString ( "P1" );

    if ( dot.team_id == 2 )
        return QString ( "P2" );

    return "";
}

void bot_katagodots_manager::send_text ( const QString& text, bool to_lock  )
{
    if ( text.isEmpty () )
        return;

    if ( is_locked () )
    {
        m_commands.push ( std::make_pair ( text, to_lock ) );
        return;
    }

    if ( to_lock )
        lock ();

    if ( text.contains ( ' ' ) )
        m_current_command_sent = text.left ( text.indexOf ( ' ' ) );
    else
        m_current_command_sent = text;

    qDebug ().noquote () << ">" << text;

    m_process->write ( ( text + "\n" ).toLatin1 () );

    if ( !m_process->waitForBytesWritten ( 3000 ) )
    {
        WARNING ( "waitForBytesWritten - 3000" );
        return; // need restart
    }

    if ( !m_process->waitForReadyRead ( 3000 ) )
    {
        WARNING ( "waitForReadyRead - 3000" );
        return; // need restart
    }

    if ( !is_locked () )
        send_next ();
}

void bot_katagodots_manager::force_stop ()
{
    if ( m_process->state () != QProcess::ProcessState::NotRunning )
    {
        unlock ();
        send_text ( QString ( "quit" ), false /*to_lock*/ );

        if ( !m_process->waitForFinished ( 3000 ) )
        {
            m_process->kill ();
            m_process->waitForFinished ();
        }
    }
}

void bot_katagodots_manager::lock ()
{
    m_is_locked = true;
}

void bot_katagodots_manager::unlock ()
{
    m_is_locked = false;
}

bool bot_katagodots_manager::is_locked () const
{
    return m_is_locked;
}

void bot_katagodots_manager::send_next ()
{
    if ( m_commands.empty () )
        return;

    std::pair < QString, bool > command = m_commands.front ();
    m_commands.pop ();

    send_text ( command.first, command.second );
}

void bot_katagodots_manager::clear_commands ()
{
   std::queue < std::pair < QString, bool > > empty;
   std::swap ( m_commands, empty );
}

// --------------------------------------------------------------------------------------------------------------------
