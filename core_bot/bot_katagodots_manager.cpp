#include "bot_katagodots_manager.h"

#include "app_defines.h"
#include "common_io.h"

#include "core.h"
#include "path_manager.h"
#include "app_settings_connection.h"

#include "bot_engine_backend.h"
#include "bot_katagodots_backend.h"
#include "bot_oppai_backend.h"

#include "data_bot_battle_rules.h"
#include "data_bot_dot.h"
#include "data_bot_start_position.h"

#include <QDebug>
#include <QDir>
#include <QFile>
#include <QMutex>

#include <algorithm>

#define DEBUG( debug ) qDebug ().noquote () << "engine ::" << debug
#define WARNING( debug ) qWarning ().noquote () << "engine ::" << debug

bot_katagodots_manager::bot_katagodots_manager ()
    : QThread ()
{
    app_defines::log_init ( this );

    m_mutex_lock_data = std::unique_ptr < QMutex > ( new QMutex () );

    moveToThread ( this );

    start ();

    init ();
}

bot_katagodots_manager::~bot_katagodots_manager ()
{
    app_defines::log_destroy ( this );

    quit ();
    wait ();
}

bool bot_katagodots_manager::is_oppai_model ( const QString& model_name )
{
    return model_name.endsWith ( QStringLiteral ( ".bpk" ), Qt::CaseInsensitive );
}

bool bot_katagodots_manager::is_ready_to_play () const
{
    QMutexLocker locker ( m_mutex_lock_data.get () );
    return m_is_ready_to_play;
}

QString bot_katagodots_manager::get_info () const
{
    QMutexLocker locker ( m_mutex_lock_data.get () );
    return m_info;
}

data_katagodots_config bot_katagodots_manager::get_config () const
{
    QMutexLocker locker ( m_mutex_lock_data.get () );
    return m_config;
}

std::vector < QString > bot_katagodots_manager::get_models_list () const
{
    QMutexLocker locker ( m_mutex_lock_data.get () );
    return m_models;
}

QString bot_katagodots_manager::get_selected_model () const
{
    QMutexLocker locker ( m_mutex_lock_data.get () );
    return m_selected_model;
}

void bot_katagodots_manager::save_config ( data_katagodots_config& config )
{
    QMetaObject::invokeMethod ( this, "do_save_config", Qt::BlockingQueuedConnection, Q_ARG ( data_katagodots_config, config ) );
}

void bot_katagodots_manager::load_config ()
{
    QMetaObject::invokeMethod ( this, "do_load_config", Qt::BlockingQueuedConnection );
}

void bot_katagodots_manager::apply_default_board_size ( int width, int height )
{
    QMetaObject::invokeMethod ( this, "do_apply_default_board_size", Qt::BlockingQueuedConnection, Q_ARG ( int, width ), Q_ARG ( int, height ) );
}

void bot_katagodots_manager::prepare_board_size ( int width, int height )
{
    QMetaObject::invokeMethod ( this, "do_prepare_board_size", Qt::BlockingQueuedConnection, Q_ARG ( int, width ), Q_ARG ( int, height ) );
}

void bot_katagodots_manager::restart ()
{
    QMetaObject::invokeMethod ( this, "do_restart", Qt::BlockingQueuedConnection );
}

void bot_katagodots_manager::set_model ( const QString& model_name )
{
    QMetaObject::invokeMethod ( this, "do_set_model", Qt::BlockingQueuedConnection, Q_ARG ( QString, model_name ) );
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

void bot_katagodots_manager::stop_game ()
{
    QMetaObject::invokeMethod ( this, "do_stop_game", Qt::BlockingQueuedConnection );
}

// --------------------------------------------------------------------------------------------------------------------

void bot_katagodots_manager::init ()
{
    QString app_dir = core::paths ()->app_dir;
    QString data_dir = core::paths ()->app_data;
    QString models_dir = core::paths ()->models_dir;
    QString logs_dir = core::paths ()->logs_dir;

    QString selected_model = core::settings_connection ()->selected_model;

    QMetaObject::invokeMethod ( this, "do_init", Qt::BlockingQueuedConnection,
                                Q_ARG ( QString, app_dir ),
                                Q_ARG ( QString, data_dir ),
                                Q_ARG ( QString, models_dir ),
                                Q_ARG ( QString, logs_dir ),
                                Q_ARG ( QString, selected_model ) );
}

// --------------------------------------------------------------------------------------------------------------------

void bot_katagodots_manager::do_init ( const QString& app_dir, const QString& data_dir, const QString& models_dir, const QString& logs_dir, const QString& selected_model )
{
    m_app_dir = app_dir;
    m_data_dir = data_dir;
    m_models_dir = models_dir;
    m_logs_dir = logs_dir;
    m_config_file_path = data_dir + QDir::separator () + "katagodots.cfg";

    m_selected_model = selected_model;

    connect ( this, &QThread::finished, this, [ this ] () { force_stop (); }, Qt::DirectConnection );
}

void bot_katagodots_manager::do_save_config ( const data_katagodots_config& config )
{
    QByteArray file_data;

    {
        QMutexLocker locker ( m_mutex_lock_data.get () );
        m_config = config;

        file_data = common_io::read_file_data ( m_config_file_path );
        m_config.replace_values ( file_data );
    }

    common_io::save_file_data ( m_config_file_path, file_data );
}

void bot_katagodots_manager::do_load_config ()
{
    QMutexLocker locker ( m_mutex_lock_data.get () );
    m_config.load_from ( common_io::read_file_data ( m_config_file_path ) );
}

void bot_katagodots_manager::do_apply_default_board_size ( int width, int height )
{
    if ( m_backend )
        m_backend->apply_default_board_size ( width, height );
}

void bot_katagodots_manager::do_prepare_board_size ( int width, int height )
{
    if ( !m_backend )
        return;

    if ( m_backend->needs_restart_on_board_size ( width, height ) )
    {
        m_backend->apply_default_board_size ( width, height );
        do_restart ();
    }
}

void bot_katagodots_manager::do_restart ()
{
    force_stop ();

    QString selected_model;
    QString model_file_path;

    {
        QMutexLocker locker ( m_mutex_lock_data.get () );

        fill_models_list ();

        if ( m_selected_model.isEmpty () || !contains_model ( m_selected_model ) )
            select_last_model ();

        selected_model = m_selected_model;
        model_file_path = m_models_dir + QDir::separator () + m_selected_model;
    }

    if ( selected_model.isEmpty () || !QFile::exists ( model_file_path ) )
    {
        WARNING ( QString ( "model does not exist: %1" ).arg ( model_file_path ) );
        return;
    }

    if ( is_oppai_model ( selected_model ) )
    {
        DEBUG ( QString ( "selected Oppai backend for model: %1" ).arg ( selected_model ) );
        m_backend = std::unique_ptr < bot_engine_backend > ( new bot_oppai_backend ( m_app_dir, m_data_dir, m_logs_dir ) );
    }
    else
    {
        DEBUG ( QString ( "selected KataGoDots backend for model: %1" ).arg ( selected_model ) );
        m_backend = std::unique_ptr < bot_engine_backend > ( new bot_katagodots_backend ( m_app_dir, m_data_dir, m_logs_dir ) );
    }

    connect ( m_backend.get (), &bot_engine_backend::on_ready_changed, this, &bot_katagodots_manager::do_backend_ready_changed );
    connect ( m_backend.get (), &bot_engine_backend::on_info_changed, this, &bot_katagodots_manager::do_backend_info_changed );
    connect ( m_backend.get (), &bot_engine_backend::on_move_generated, this, &bot_katagodots_manager::on_move_generated );
    connect ( m_backend.get (), &bot_engine_backend::on_resign_generated, this, &bot_katagodots_manager::on_resign_generated );
    connect ( m_backend.get (), &bot_engine_backend::on_ground_generated, this, &bot_katagodots_manager::on_ground_generated );
    connect ( m_backend.get (), &bot_engine_backend::on_error, this, &bot_katagodots_manager::on_error );

    m_backend->start_engine ( selected_model, model_file_path );
}

void bot_katagodots_manager::do_set_model ( const QString& model_name )
{
    {
        QMutexLocker locker ( m_mutex_lock_data.get () );

        if ( m_selected_model == model_name )
            return;

        m_selected_model = model_name;
    }

    Q_EMIT on_selected_model_changed ();

    do_restart ();
}

void bot_katagodots_manager::do_set_battle_rules ( const data_bot_battle_rules& battle_rules )
{
    if ( m_backend )
        m_backend->set_battle_rules ( battle_rules );
}

void bot_katagodots_manager::do_set_start_position ( const data_bot_start_position& start_position )
{
    if ( m_backend )
        m_backend->set_start_position ( start_position );
}

void bot_katagodots_manager::do_show_board ()
{
    if ( m_backend )
        m_backend->show_board ();
}

void bot_katagodots_manager::do_set_move ( const data_bot_dot& dot )
{
    if ( m_backend )
        m_backend->set_move ( dot );
}

void bot_katagodots_manager::do_gen_move ( const data_bot_dot& dot )
{
    if ( m_backend )
        m_backend->gen_move ( dot );
}

void bot_katagodots_manager::do_undo ()
{
    if ( m_backend )
        m_backend->undo ();
}

void bot_katagodots_manager::do_stop_game ()
{
    if ( m_backend )
        m_backend->stop_game ();
}

void bot_katagodots_manager::do_backend_ready_changed ( bool ready )
{
    bool changed = false;
    {
        QMutexLocker locker ( m_mutex_lock_data.get () );
        changed = ( m_is_ready_to_play != ready );
        m_is_ready_to_play = ready;
    }

    if ( changed )
        Q_EMIT on_ready_to_play_changed ();
}

void bot_katagodots_manager::do_backend_info_changed ( const QString& info )
{
    {
        QMutexLocker locker ( m_mutex_lock_data.get () );
        m_info = info;
    }

    Q_EMIT on_info ();
}

// --------------------------------------------------------------------------------------------------------------------

void bot_katagodots_manager::force_stop ()
{
    if ( m_backend )
    {
        m_backend->disconnect ( this );
        m_backend->stop_engine ();
        m_backend.reset ();
    }

    bool was_ready = false;
    {
        QMutexLocker locker ( m_mutex_lock_data.get () );
        was_ready = m_is_ready_to_play;
        m_is_ready_to_play = false;
    }

    if ( was_ready )
        Q_EMIT on_ready_to_play_changed ();
}

// --------------------------------------------------------------------------------------------------------------------

void bot_katagodots_manager::fill_models_list ()
{
    m_models.clear ();

    QDir dir ( m_models_dir );

    foreach ( const QFileInfo& file_info, dir.entryInfoList ( QDir::Files | QDir::NoDotAndDotDot ) )
    {
        // Ignore sidecar JSON config files placed alongside .bpk models.
        if ( file_info.suffix ().compare ( QStringLiteral ( "json" ), Qt::CaseInsensitive ) == 0 )
            continue;

        m_models.push_back ( file_info.fileName () );
    }

    Q_EMIT on_models_list_changed ();
}

void bot_katagodots_manager::select_last_model ()
{
    if ( m_models.empty () )
        return;

    m_selected_model = m_models.back ();

    Q_EMIT on_selected_model_changed ();
}

bool bot_katagodots_manager::contains_model ( const QString& model_name )
{
    auto it = find_model ( model_name );

    return it != std::end ( m_models );
}

std::vector < QString >::iterator bot_katagodots_manager::find_model ( const QString& model_name )
{
    return std::find_if ( m_models.begin (), m_models.end (),
                          [ &model_name ] ( const QString& model ) -> bool
    {
        return model == model_name;
    } );
}
