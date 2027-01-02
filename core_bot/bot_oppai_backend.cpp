#include "bot_oppai_backend.h"

#include "common_io.h"
#include "data_bot_dot.h"
#include "data_bot_start_position.h"

#include <QDebug>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QProcessEnvironment>

#include <algorithm>
#include <cmath>

#define DEBUG( debug ) qDebug ().noquote () << "oppai ::" << debug
#define WARNING( debug ) qWarning ().noquote () << "oppai ::" << debug

bot_oppai_backend::bot_oppai_backend ( const QString& app_dir,
                                       const QString& data_dir,
                                       const QString& logs_dir,
                                       QObject* parent )
    : bot_engine_backend ( parent )
    , m_app_dir ( app_dir )
    , m_data_dir ( data_dir )
    , m_logs_dir ( logs_dir )
{
    m_process = std::unique_ptr < QProcess > ( new QProcess () );
    m_watchdog_timer = std::unique_ptr < QTimer > ( new QTimer () );
    m_watchdog_timer->setSingleShot ( true );

    connect ( m_process.get (), &QProcess::started, this, &bot_oppai_backend::do_started );
    connect ( m_process.get (), &QProcess::finished, this, &bot_oppai_backend::do_finished );
    connect ( m_process.get (), &QProcess::errorOccurred, this, &bot_oppai_backend::do_error );
    connect ( m_process.get (), &QProcess::readyReadStandardOutput, this, &bot_oppai_backend::do_ready_read_stdout );
    connect ( m_watchdog_timer.get (), &QTimer::timeout, this, &bot_oppai_backend::do_watchdog_timeout );

    m_process->setProcessChannelMode ( QProcess::SeparateChannels );
    m_process->setInputChannelMode ( QProcess::ManagedInputChannel );
}

bot_oppai_backend::~bot_oppai_backend ()
{
    stop_engine ();
}

// --------------------------------------------------------------------------------------------------------------------

void bot_oppai_backend::load_config ()
{
    const QStringList candidates = {
        m_data_dir + QDir::separator () + "oppai.cfg",
        m_data_dir + QDir::separator () + "oppai_adapter.cfg",
        m_app_dir + QDir::separator () + "oppai.cfg"
    };

    for ( const QString& path : candidates )
    {
        if ( QFile::exists ( path ) )
        {
            DEBUG ( "loading config:" << path );
            m_config.load_from ( common_io::read_file_data ( path ) );
            return;
        }
    }

    DEBUG ( "no oppai.cfg found, using built-in defaults" );
    m_config.reset_defaults ();
}

QString bot_oppai_backend::resolve_work_dir () const
{
    if ( !m_config.oppai_work_dir.isEmpty () )
        return QDir::toNativeSeparators ( m_config.oppai_work_dir );

    const QStringList candidates = {
        m_app_dir + QDir::separator () + "oppai",
        QDir::cleanPath ( m_app_dir + "/../oppai-rs" )
    };

    for ( const QString& dir : candidates )
    {
        if ( QFile::exists ( dir + "/burn.toml" ) ||
             QFile::exists ( dir + "/cubecl.toml" ) ||
             QFile::exists ( dir + "/Cargo.toml" ) ||
             QFile::exists ( dir + "/oppai-cli.exe" ) )
        {
            return QDir::toNativeSeparators ( dir );
        }
    }

    return QDir::toNativeSeparators ( m_app_dir );
}

QString bot_oppai_backend::resolve_cli_path ( const QString& work_dir ) const
{
    if ( !m_config.oppai_cli_path.isEmpty () )
        return QDir::toNativeSeparators ( m_config.oppai_cli_path );

    const QStringList candidates = {
        m_app_dir + QDir::separator () + "oppai" + QDir::separator () + "oppai-cli.exe",
        work_dir + QDir::separator () + "target" + QDir::separator () + "release" + QDir::separator () + "oppai-cli.exe",
        work_dir + QDir::separator () + "oppai-cli.exe",
        m_app_dir + QDir::separator () + "oppai-cli.exe"
    };

    for ( const QString& path : candidates )
    {
        if ( QFile::exists ( path ) )
            return QDir::toNativeSeparators ( path );
    }

    return QDir::toNativeSeparators ( candidates.first () );
}

QString bot_oppai_backend::resolve_model_config ( const QString& work_dir, const QString& model_file_path ) const
{
    if ( !m_config.model_config_path.isEmpty () )
        return QDir::toNativeSeparators ( m_config.model_config_path );

    QFileInfo model_info ( model_file_path );
    const QString sidecar = model_info.absolutePath () + QDir::separator () + model_info.completeBaseName () + ".json";
    if ( QFile::exists ( sidecar ) )
        return QDir::toNativeSeparators ( sidecar );

    const QStringList candidates = {
        work_dir + QDir::separator () + "zero-burn" + QDir::separator () + "configs" + QDir::separator () + "b10c256nbt.json",
        m_app_dir + QDir::separator () + "oppai" + QDir::separator () + "b10c256nbt.json",
        m_data_dir + QDir::separator () + "b10c256nbt.json"
    };

    for ( const QString& path : candidates )
    {
        if ( QFile::exists ( path ) )
            return QDir::toNativeSeparators ( path );
    }

    return QDir::toNativeSeparators ( candidates.first () );
}

QString bot_oppai_backend::resolve_log_file_path () const
{
    QFileInfo info ( m_config.oppai_log_file );
    if ( info.isAbsolute () )
        return QDir::toNativeSeparators ( m_config.oppai_log_file );

    return QDir::toNativeSeparators ( m_logs_dir + QDir::separator () + m_config.oppai_log_file );
}

QString bot_oppai_backend::format_info_html () const
{
    return QString ( "Powered by <b>Oppai-rs</b> <b>Zero</b> (%1), Size: <b>39</b>x<b>32</b><br>Model: <b>%2</b>" )
        .arg ( m_config.backend_label (), m_model_name );
}

QString bot_oppai_backend::team_to_oppai_player ( int team_id )
{
    return team_id == 1 ? QStringLiteral ( "Red" ) : QStringLiteral ( "Black" );
}

QByteArray bot_oppai_backend::serialize_json_line ( const QJsonObject& obj )
{
    QByteArray line = QJsonDocument ( obj ).toJson ( QJsonDocument::Compact );
    line.append ( '\n' );
    return line;
}

// --------------------------------------------------------------------------------------------------------------------

bool bot_oppai_backend::needs_restart_on_board_size ( int /*width*/, int /*height*/ )
{
    // oppai-cli supports changing board size instantly via the Init JSON command.
    return false;
}

void bot_oppai_backend::start_engine ( const QString& model_name, const QString& model_file_path )
{
    stop_engine ();
    load_config ();

    m_model_name = model_name;
    m_is_ready = false;
    m_board_initialized = false;
    m_history.clear ();
    m_pending_candidates.clear ();
    m_stdout_buffer.clear ();
    m_queue.clear ();
    m_has_in_flight = false;

    if ( !QFile::exists ( model_file_path ) )
    {
        WARNING ( "model file does not exist:" << model_file_path );
        return;
    }

    const QString work_dir = resolve_work_dir ();
    const QString cli_path = resolve_cli_path ( work_dir );
    const QString model_cfg = resolve_model_config ( work_dir, model_file_path );
    const QString log_path = resolve_log_file_path ();

    if ( !QFile::exists ( cli_path ) )
    {
        WARNING ( "oppai-cli does not exist:" << cli_path );
        return;
    }

    if ( !QFile::exists ( model_cfg ) )
    {
        WARNING ( "model config does not exist:" << model_cfg );
        return;
    }

    QStringList args;
    args << "--solver" << "Zero"
         << "--model" << model_file_path
         << "--model-config" << model_cfg
         << "--device" << m_config.device;

    if ( m_config.half )
        args << "--half";

    if ( m_config.ponder )
    {
        args << "--ponder"
             << "--max-ponder-time" << QString ( "%1s" ).arg ( std::max ( 1, m_config.max_ponder_time_secs ) );
    }

    if ( m_config.has_draw_contempt )
        args << "--draw-contempt" << QString::number ( m_config.draw_contempt, 'g', 6 );

    QProcessEnvironment env = QProcessEnvironment::systemEnvironment ();
    env.insert ( QStringLiteral ( "RUST_LOG" ), m_config.oppai_rust_log );

    m_process->setProcessEnvironment ( env );
    m_process->setWorkingDirectory ( work_dir );
    m_process->setStandardErrorFile ( log_path, QIODevice::Append );

    DEBUG ( QString ( "start %1 %2" ).arg ( cli_path, args.join ( ' ' ) ) );
    DEBUG ( QString ( "working directory: %1 (stderr -> %2)" ).arg ( work_dir, log_path ) );

    m_process->start ( cli_path, args );

    if ( !m_process->waitForStarted ( 30000 ) )
    {
        WARNING ( "oppai-cli failed to start" );
        return;
    }
}

void bot_oppai_backend::stop_engine ()
{
    if ( m_watchdog_timer )
        m_watchdog_timer->stop ();

    m_queue.clear ();
    m_pending_candidates.clear ();
    m_stdout_buffer.clear ();
    m_has_in_flight = false;
    m_board_initialized = false;
    m_history.clear ();

    if ( m_process && m_process->state () != QProcess::NotRunning )
    {
        send_stop_signal ();
        m_process->closeWriteChannel ();

        if ( !m_process->waitForFinished ( 3000 ) )
        {
            m_process->kill ();
            m_process->waitForFinished ( 3000 );
        }
    }

    m_is_ready = false;
}

void bot_oppai_backend::stop_game ()
{
    DEBUG ( "stop_game: cancelling active search / pondering" );

    if ( m_watchdog_timer )
        m_watchdog_timer->stop ();

    m_pending_candidates.clear ();
    m_board_initialized = false;
    m_history.clear ();

    // Remove queued non-warmup requests.
    std::deque < pending_request > kept;
    for ( const pending_request& req : m_queue )
    {
        if ( req.kind == request_kind::warmup_init ||
             req.kind == request_kind::warmup_put ||
             req.kind == request_kind::warmup_analyze )
        {
            kept.push_back ( req );
        }
    }
    m_queue.swap ( kept );

    if ( m_has_in_flight &&
         m_in_flight.kind != request_kind::warmup_init &&
         m_in_flight.kind != request_kind::warmup_put &&
         m_in_flight.kind != request_kind::warmup_analyze )
    {
        m_in_flight.cancelled = true;
    }

    send_stop_signal ();
}

// --------------------------------------------------------------------------------------------------------------------

void bot_oppai_backend::set_battle_rules ( const data_bot_battle_rules& battle_rules )
{
    m_rules = battle_rules;
    m_width = std::max ( 2, battle_rules.size_width );
    m_height = std::max ( 2, battle_rules.size_height );
    // KataGo komi 0.5 favors P2 (Black); oppai komi_x_2 > 0 favors Red (P1).
    m_base_komi_x_2 = battle_rules.use_no_draw ? -1 : 0;
    m_board_initialized = false;
    m_history.clear ();
    m_pending_candidates.clear ();

    DEBUG ( QString ( "battle rules: %1x%2, no_draw=%3 (komi_x_2=%4), capture_empty=%5, turn_time=%6s, player_time=%7s" )
                .arg ( m_width )
                .arg ( m_height )
                .arg ( battle_rules.use_no_draw )
                .arg ( m_base_komi_x_2 )
                .arg ( battle_rules.use_capture_empty )
                .arg ( battle_rules.turn_time_secs )
                .arg ( battle_rules.player_time_secs ) );

    if ( battle_rules.use_capture_empty )
    {
        WARNING ( "use_capture_empty=true requested, but oppai-rs implements classic Dots rules (empty bases are not immediately captured)." );
    }
}

void bot_oppai_backend::set_start_position ( const data_bot_start_position& start_position )
{
    m_board_initialized = false;
    m_history.clear ();
    m_pending_candidates.clear ();

    enqueue_init ( m_width, m_height, m_base_komi_x_2 );
    m_board_initialized = true;
    m_active_komi_x_2 = m_base_komi_x_2;

    int placed = 0;
    for ( const data_bot_dot& dot : start_position.dots )
    {
        if ( dot.I < 1 || dot.I > m_width || dot.J < 1 || dot.J > m_height )
        {
            WARNING ( QString ( "start position dot out of bounds: %1-%2 (%3x%4)" )
                          .arg ( dot.I ).arg ( dot.J ).arg ( m_width ).arg ( m_height ) );
            continue;
        }

        const int x = dot.I - 1;
        const int y = m_height - dot.J;
        enqueue_put_point ( x, y, dot.team_id );
        m_history.push_back ( { x, y, dot.team_id } );
        ++placed;
    }

    DEBUG ( QString ( "set_start_position: queued %1 stones" ).arg ( placed ) );
}

void bot_oppai_backend::show_board ()
{
    DEBUG ( QString ( "board %1x%2, moves=%3, komi_x_2=%4" )
                .arg ( m_width )
                .arg ( m_height )
                .arg ( static_cast < int > ( m_history.size () ) )
                .arg ( m_active_komi_x_2 ) );
}

void bot_oppai_backend::set_move ( const data_bot_dot& dot )
{
    ensure_initialized ();

    if ( dot.I < 1 || dot.I > m_width || dot.J < 1 || dot.J > m_height )
    {
        WARNING ( QString ( "set_move out of bounds: P%1 %2-%3 (%4x%5)" )
                      .arg ( dot.team_id ).arg ( dot.I ).arg ( dot.J ).arg ( m_width ).arg ( m_height ) );
        return;
    }

    const int x = dot.I - 1;
    const int y = m_height - dot.J;
    enqueue_put_point ( x, y, dot.team_id );
    m_history.push_back ( { x, y, dot.team_id } );
}

void bot_oppai_backend::gen_move ( const data_bot_dot& dot )
{
    if ( m_config.has_force_bot_komi )
    {
        // forceBotKomi is from the bot's own perspective (e.g. -0.5 => bot loses draws).
        // oppai-cli komi_x_2 is from Red (P1)'s perspective, so negate when bot plays Black (P2).
        const int bot_k2 = qRound ( m_config.force_bot_komi * 2.0 );
        const int desired_k2 = ( dot.team_id == 1 ) ? bot_k2 : -bot_k2;

        if ( !m_board_initialized )
        {
            enqueue_init ( m_width, m_height, desired_k2 );
            m_board_initialized = true;
            m_active_komi_x_2 = desired_k2;
        }
        else if ( m_active_komi_x_2 != desired_k2 )
        {
            DEBUG ( QString ( "re-initializing with komi_x_2=%1 (was %2) and replaying %3 moves" )
                        .arg ( desired_k2 )
                        .arg ( m_active_komi_x_2 )
                        .arg ( static_cast < int > ( m_history.size () ) ) );
            enqueue_init ( m_width, m_height, desired_k2 );
            m_active_komi_x_2 = desired_k2;
            for ( const move_record& mv : m_history )
                enqueue_put_point ( mv.x, mv.y, mv.team_id );
        }
    }
    else
    {
        ensure_initialized ();
    }

    QJsonObject constraint;
    int watchdog_ms = 0;
    QString budget_desc;
    compute_search_budget ( constraint, watchdog_ms, budget_desc );

    QJsonObject req_obj;
    req_obj [ "command" ] = QStringLiteral ( "Analyze" );
    req_obj [ "player" ] = team_to_oppai_player ( dot.team_id );
    req_obj [ "constraint" ] = constraint;

    pending_request req;
    req.kind = request_kind::analyze;
    req.payload = serialize_json_line ( req_obj );
    req.team_id = dot.team_id;
    req.timeout_ms = watchdog_ms;

    DEBUG ( QString ( "gen_move P%1 (%2, watchdog=%3ms)" ).arg ( dot.team_id ).arg ( budget_desc ).arg ( watchdog_ms ) );
    enqueue_request ( std::move ( req ) );
}

void bot_oppai_backend::undo ()
{
    if ( !m_board_initialized )
        return;

    if ( !m_history.empty () )
        m_history.pop_back ();

    QJsonObject req_obj;
    req_obj [ "command" ] = QStringLiteral ( "Undo" );

    pending_request req;
    req.kind = request_kind::undo;
    req.payload = serialize_json_line ( req_obj );
    enqueue_request ( std::move ( req ) );
}

// --------------------------------------------------------------------------------------------------------------------

void bot_oppai_backend::ensure_initialized ()
{
    if ( !m_board_initialized )
    {
        enqueue_init ( m_width, m_height, m_base_komi_x_2 );
        m_board_initialized = true;
        m_active_komi_x_2 = m_base_komi_x_2;
        m_history.clear ();
    }
}

void bot_oppai_backend::enqueue_init ( int width, int height, int komi_x_2, bool is_warmup )
{
    QJsonObject req_obj;
    req_obj [ "command" ] = QStringLiteral ( "Init" );
    req_obj [ "width" ] = width;
    req_obj [ "height" ] = height;
    req_obj [ "komi_x_2" ] = komi_x_2;

    pending_request req;
    req.kind = is_warmup ? request_kind::warmup_init : request_kind::init;
    req.payload = serialize_json_line ( req_obj );
    enqueue_request ( std::move ( req ) );
}

void bot_oppai_backend::enqueue_put_point ( int x, int y, int team_id, request_kind kind, double weight, int candidate_count, bool front )
{
    QJsonObject coords_obj;
    coords_obj [ "x" ] = x;
    coords_obj [ "y" ] = y;

    QJsonObject req_obj;
    req_obj [ "command" ] = QStringLiteral ( "PutPoint" );
    req_obj [ "coords" ] = coords_obj;
    req_obj [ "player" ] = team_to_oppai_player ( team_id );

    pending_request req;
    req.kind = kind;
    req.payload = serialize_json_line ( req_obj );
    req.team_id = team_id;
    req.x = x;
    req.y = y;
    req.weight = weight;
    req.candidate_count = candidate_count;
    enqueue_request ( std::move ( req ), front );
}

void bot_oppai_backend::compute_search_budget ( QJsonObject& out_constraint, int& out_watchdog_ms, QString& out_desc ) const
{
    double effective_cap = m_config.hard_timeout_secs > 0.0 ? m_config.hard_timeout_secs : 0.0;

    if ( m_config.use_battle_time_control )
    {
        if ( m_rules.turn_time_secs > 0 )
        {
            const double turn_cap = ( m_rules.turn_time_secs > 2 )
                ? static_cast < double > ( m_rules.turn_time_secs - 2 )
                : std::max ( 0.5, m_rules.turn_time_secs * 0.5 );
            effective_cap = ( effective_cap > 0.0 ) ? std::min ( effective_cap, turn_cap ) : turn_cap;
        }

        if ( m_rules.player_time_secs > 0 )
        {
            const double player_cap = std::max ( 1.5, m_rules.player_time_secs / 25.0 );
            effective_cap = ( effective_cap > 0.0 ) ? std::min ( effective_cap, player_cap ) : player_cap;
        }
    }

    if ( m_config.max_visits > 0 )
    {
        const double complexity = static_cast < double > ( m_config.max_visits ) / 1000.0;
        out_constraint [ "type" ] = QStringLiteral ( "Complexity" );
        out_constraint [ "value" ] = complexity;

        double cap = effective_cap;
        if ( m_config.max_time_secs > 0.0 )
            cap = ( cap > 0.0 ) ? std::min ( cap, m_config.max_time_secs ) : m_config.max_time_secs;

        out_watchdog_ms = cap > 0.0 ? std::max ( 500, qRound ( cap * 1000.0 ) ) : 0;
        out_desc = QString ( "Complexity(%1, visits=%2)" ).arg ( complexity, 0, 'f', 3 ).arg ( m_config.max_visits );
    }
    else if ( m_config.max_time_secs > 0.0 || effective_cap > 0.0 )
    {
        double time_sec = ( m_config.max_time_secs > 0.0 && effective_cap > 0.0 )
            ? std::min ( m_config.max_time_secs, effective_cap )
            : std::max ( m_config.max_time_secs, effective_cap );

        const int time_ms = std::max ( 50, qRound ( time_sec * 1000.0 ) );
        out_constraint [ "type" ] = QStringLiteral ( "Time" );
        out_constraint [ "value" ] = time_ms;
        out_watchdog_ms = time_ms + 1500;
        out_desc = QString ( "Time(%1ms)" ).arg ( time_ms );
    }
    else
    {
        out_constraint [ "type" ] = QStringLiteral ( "Complexity" );
        out_constraint [ "value" ] = 0.25;
        out_watchdog_ms = 15000;
        out_desc = QStringLiteral ( "Complexity(0.250)" );
    }
}

void bot_oppai_backend::enqueue_request ( pending_request req, bool front )
{
    if ( front )
        m_queue.push_front ( std::move ( req ) );
    else
        m_queue.push_back ( std::move ( req ) );

    send_next_request ();
}

void bot_oppai_backend::send_next_request ()
{
    if ( m_has_in_flight || m_queue.empty () )
        return;

    if ( !m_process || m_process->state () != QProcess::Running )
        return;

    m_in_flight = std::move ( m_queue.front () );
    m_queue.pop_front ();
    m_has_in_flight = true;

    m_request_timer.restart ();
    m_process->write ( m_in_flight.payload );

    if ( m_in_flight.timeout_ms > 0 )
        m_watchdog_timer->start ( m_in_flight.timeout_ms );
    else
        m_watchdog_timer->stop ();
}

void bot_oppai_backend::send_stop_signal ()
{
    if ( !m_process || m_process->state () != QProcess::Running )
        return;

    static const QByteArray stop_line = "{\"command\":\"Stop\"}\n";
    m_process->write ( stop_line );
}

// --------------------------------------------------------------------------------------------------------------------

void bot_oppai_backend::do_started ()
{
    DEBUG ( "oppai-cli started" );

    if ( m_config.warmup )
    {
        DEBUG ( "running warm-up (39x32, 1 visit)..." );
        m_warmup_timer.restart ();

        enqueue_init ( 39, 32, 0, true );
        // Place 2 stones so Oppai bypasses its initial heuristic and initializes Zero/GPU kernels.
        enqueue_put_point ( 19, 16, 1, request_kind::warmup_put );
        enqueue_put_point ( 18, 16, 2, request_kind::warmup_put );

        QJsonObject constraint;
        constraint [ "type" ] = QStringLiteral ( "Complexity" );
        constraint [ "value" ] = 0.001;

        QJsonObject req_obj;
        req_obj [ "command" ] = QStringLiteral ( "Analyze" );
        req_obj [ "player" ] = QStringLiteral ( "Red" );
        req_obj [ "constraint" ] = constraint;

        pending_request req;
        req.kind = request_kind::warmup_analyze;
        req.payload = serialize_json_line ( req_obj );
        req.timeout_ms = 120000;
        enqueue_request ( std::move ( req ) );
    }
    else
    {
        finish_warmup ();
    }
}

void bot_oppai_backend::finish_warmup ()
{
    m_board_initialized = false;
    m_active_komi_x_2 = 0;
    m_history.clear ();
    m_is_ready = true;

    const QString info = format_info_html ();
    DEBUG ( "ready:" << info );

    Q_EMIT on_info_changed ( info );
    Q_EMIT on_ready_changed ( true );
}

void bot_oppai_backend::do_finished ( int exit_code, QProcess::ExitStatus exit_status )
{
    DEBUG ( QString ( "oppai-cli finished (code=%1, status=%2)" ).arg ( exit_code ).arg ( static_cast < int > ( exit_status ) ) );

    m_watchdog_timer->stop ();
    m_is_ready = false;
    m_has_in_flight = false;
    m_queue.clear ();
    m_pending_candidates.clear ();
    m_stdout_buffer.clear ();

    Q_EMIT on_ready_changed ( false );
}

void bot_oppai_backend::do_error ( QProcess::ProcessError error )
{
    WARNING ( "oppai-cli process error:" << error );

    m_watchdog_timer->stop ();
    m_is_ready = false;
    m_has_in_flight = false;

    Q_EMIT on_ready_changed ( false );
    Q_EMIT on_error ();
}

void bot_oppai_backend::do_watchdog_timeout ()
{
    if ( !m_has_in_flight )
        return;

    WARNING ( QString ( "watchdog timeout (%1ms) — sending Stop to oppai-cli" ).arg ( m_in_flight.timeout_ms ) );
    send_stop_signal ();
}

void bot_oppai_backend::do_ready_read_stdout ()
{
    m_stdout_buffer.append ( m_process->readAllStandardOutput () );

    int nl = m_stdout_buffer.indexOf ( '\n' );
    while ( nl != -1 )
    {
        QByteArray line = m_stdout_buffer.left ( nl ).trimmed ();
        m_stdout_buffer.remove ( 0, nl + 1 );

        if ( !line.isEmpty () )
            handle_response_line ( line );

        nl = m_stdout_buffer.indexOf ( '\n' );
    }
}

void bot_oppai_backend::handle_response_line ( const QByteArray& line )
{
    QJsonParseError parse_err;
    QJsonDocument doc = QJsonDocument::fromJson ( line, &parse_err );
    if ( parse_err.error != QJsonParseError::NoError || !doc.isObject () )
    {
        WARNING ( "invalid JSON from oppai-cli:" << QString::fromUtf8 ( line ) );
        return;
    }

    if ( !m_has_in_flight )
    {
        WARNING ( "unexpected response with no request in flight:" << QString::fromUtf8 ( line ) );
        return;
    }

    m_watchdog_timer->stop ();
    const pending_request req = m_in_flight;
    m_has_in_flight = false;

    const QJsonObject obj = doc.object ();
    const QString cmd = obj [ "command" ].toString ();

    switch ( req.kind )
    {
    case request_kind::warmup_init:
    case request_kind::warmup_put:
        break;

    case request_kind::warmup_analyze:
        DEBUG ( QString ( "warm-up finished in %1s" ).arg ( m_warmup_timer.elapsed () / 1000.0, 0, 'f', 2 ) );
        finish_warmup ();
        break;

    case request_kind::init:
        if ( cmd != QLatin1String ( "Init" ) )
            WARNING ( "unexpected response to Init:" << cmd );
        break;

    case request_kind::put_point:
        if ( !obj [ "put" ].toBool ( false ) )
            WARNING ( QString ( "oppai PutPoint returned false for (%1,%2) P%3" ).arg ( req.x ).arg ( req.y ).arg ( req.team_id ) );
        break;

    case request_kind::undo:
        if ( !obj [ "undone" ].toBool ( false ) )
            DEBUG ( "undo returned false (empty history)" );
        break;

    case request_kind::analyze:
        if ( req.cancelled )
        {
            DEBUG ( "discarding cancelled Analyze result" );
            break;
        }

        m_last_analyze_secs = m_request_timer.elapsed () / 1000.0;
        m_pending_candidates.clear ();
        m_pending_candidate_team_id = req.team_id;

        if ( obj [ "moves" ].isArray () )
        {
            const QJsonArray moves = obj [ "moves" ].toArray ();
            for ( const QJsonValue& val : moves )
            {
                const QJsonObject mv = val.toObject ();
                const QJsonObject coords = mv [ "coords" ].toObject ();
                candidate_move cand;
                cand.x = coords [ "x" ].toInt ( -1 );
                cand.y = coords [ "y" ].toInt ( -1 );
                cand.weight = mv [ "weight" ].toDouble ( 0.0 );
                if ( cand.x >= 0 && cand.x < m_width && cand.y >= 0 && cand.y < m_height )
                    m_pending_candidates.push_back ( cand );
            }
        }

        m_pending_candidate_total = static_cast < int > ( m_pending_candidates.size () );

        if ( m_pending_candidates.empty () )
        {
            DEBUG ( QString ( "gen_move P%1 (%2s) -> ground (no legal moves)" )
                        .arg ( req.team_id ).arg ( m_last_analyze_secs, 0, 'f', 2 ) );
            Q_EMIT on_ground_generated ();
        }
        else
        {
            try_next_generated_candidate ();
        }
        break;

    case request_kind::put_generated_move:
        if ( req.cancelled )
        {
            DEBUG ( "discarding cancelled put_generated_move" );
            m_pending_candidates.clear ();
            break;
        }

        if ( obj [ "put" ].toBool ( false ) )
        {
            m_history.push_back ( { req.x, req.y, req.team_id } );
            m_pending_candidates.clear ();

            const int notago_x = req.x + 1;
            const int notago_y = m_height - req.y;

            DEBUG ( QString ( "gen_move P%1 (%2s) -> %3-%4 (oppai %5,%6, weight %7, candidates %8)" )
                        .arg ( req.team_id )
                        .arg ( m_last_analyze_secs, 0, 'f', 2 )
                        .arg ( notago_x )
                        .arg ( notago_y )
                        .arg ( req.x )
                        .arg ( req.y )
                        .arg ( req.weight, 0, 'f', 4 )
                        .arg ( req.candidate_count ) );

            Q_EMIT on_move_generated ( notago_x, notago_y );
        }
        else
        {
            WARNING ( QString ( "Analyze suggested illegal move (%1,%2), trying next candidate" ).arg ( req.x ).arg ( req.y ) );
            try_next_generated_candidate ();
        }
        break;
    }

    send_next_request ();
}

void bot_oppai_backend::try_next_generated_candidate ()
{
    if ( m_pending_candidates.empty () )
    {
        DEBUG ( QString ( "gen_move P%1 -> ground (all candidates rejected)" ).arg ( m_pending_candidate_team_id ) );
        Q_EMIT on_ground_generated ();
        return;
    }

    const candidate_move cand = m_pending_candidates.front ();
    m_pending_candidates.pop_front ();

    enqueue_put_point ( cand.x,
                        cand.y,
                        m_pending_candidate_team_id,
                        request_kind::put_generated_move,
                        cand.weight,
                        m_pending_candidate_total,
                        true /*front*/ );
}
