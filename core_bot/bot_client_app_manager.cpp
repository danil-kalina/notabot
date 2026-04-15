
#include "bot_client_app_manager.h"

#include "app_defines.h"

#include "core.h"
#include "app_settings.h"
#include "app_settings_connection.h"

#include "core_bot.h"
#include "bot_state.h"
#include "bot_client_manager.h"
#include "bot_katagodots_manager.h"
#include "data_bot_app_state.h"
#include "data_bot_battle_rules.h"

#include <QTimer>

#ifdef Q_OS_WIN
#include <windows.h>
#include "version.h"
#endif

#define DEBUG( debug ) qDebug ().noquote () << "app ::" << debug
#define WARNING( debug ) qWarning ().noquote () << "app ::" << debug

bot_client_app_manager::bot_client_app_manager ()
    : bot_client_base_manager ()
{
    app_defines::log_init ( this );

    init ();
}

bot_client_app_manager::~bot_client_app_manager ()
{
    app_defines::log_destroy ( this );
}

// --------------------------------------------------------------------------------------------------------------------

void bot_client_app_manager::init ()
{
    int bot_states_count = static_cast < int > ( bot_state::COUNT );
    for ( int i = 0; i < bot_states_count; i++ )
        m_states [ static_cast < bot_state > ( i ) ] = false;

    add_command ( m_command_welcome = new welcome_bot_command () );
    add_command ( m_command_ready = new ready_bot_command () );
    add_command ( m_command_info = new info_bot_command () );
    add_command ( m_command_models_list = new models_list_bot_command () );
    add_command ( m_command_selected_model = new selected_model_bot_command () );
    add_command ( m_command_restart_katagodots = new restart_katagodots_command () );
    add_command ( m_command_use_text_protocol = new use_text_protocol_bot_command () );
    add_command ( m_command_use_binary_protocol = new use_binary_protocol_bot_command () );
    add_command ( m_command_ping = new ping_bot_command () );
    add_command ( m_command_pong = new pong_bot_command () );
    add_command ( m_command_me_authenticated = new me_authenticated_bot_command () );
    add_command ( m_command_me_diconnected = new me_diconnected_bot_command () );
    add_command ( m_command_app_state = new app_state_bot_command () );
    add_command ( m_command_app_current_page = new app_current_page_bot_command () );
    add_command ( m_command_my_battle_rules = new my_battle_rules_bot_command () );
    add_command ( m_command_my_battle_challenges = new my_battle_challenges_bot_command () );
    add_command ( m_command_my_battle_demo_challenges = new my_battle_demo_challenges_bot_command () );
    add_command ( m_command_my_battle_show_game_board = new my_battle_show_game_board_bot_command () );

    add_command ( m_command_my_battle_allow_resize_board = new my_battle_allow_resize_board_bot_command () );
    add_command ( m_command_my_battle_allow_change_start_position = new my_battle_allow_change_start_position_bot_command () );
    add_command ( m_command_my_battle_allow_change_time = new my_battle_allow_change_time_bot_command () );
    add_command ( m_command_my_battle_allow_change_number_of_dots_to_win = new my_battle_allow_change_number_of_dots_to_win_bot_command () );

    m_timer_ping = std::unique_ptr < QTimer > ( new QTimer () );
    m_timer_ping->setInterval ( 15000 );

    m_app_state = std::unique_ptr < data_bot_app_state > ( new data_bot_app_state () );
    m_battle_rules = std::unique_ptr < data_bot_battle_rules > ( new data_bot_battle_rules () );

    connect ( m_command_welcome, &simple_bot_command::on_string_from_server, this, &bot_client_app_manager::do_welcome );
    connect ( m_command_selected_model, &simple_bot_command::on_string_from_server, this, &bot_client_app_manager::do_set_model );
    connect ( m_command_restart_katagodots, &simple_bot_command::on_request_from_server, this, &bot_client_app_manager::do_restart_katagodots );
    connect ( m_command_me_authenticated, &simple_bot_command::on_request_from_server, this, &bot_client_app_manager::do_me_authenticated );
    connect ( m_command_me_diconnected, &simple_bot_command::on_request_from_server, this, &bot_client_app_manager::do_me_diconnected );
    connect ( m_command_app_state, &simple_bot_command::on_string_from_server, this, &bot_client_app_manager::do_app_state );
    connect ( m_command_app_current_page, &simple_bot_command::on_string_from_server, this, &bot_client_app_manager::do_app_current_page );
    connect ( m_command_my_battle_rules, &simple_bot_command::on_string_from_server, this, &bot_client_app_manager::do_my_battle_rules );
    connect ( m_command_my_battle_challenges, &simple_bot_command::on_string_from_server, this, &bot_client_app_manager::do_my_battle_challenges );
    connect ( m_command_my_battle_demo_challenges, &simple_bot_command::on_string_from_server, this, &bot_client_app_manager::do_my_battle_demo_challenges );
    connect ( m_command_my_battle_show_game_board, &simple_bot_command::on_string_from_server, this, &bot_client_app_manager::do_my_battle_show_game_board );

    connect ( m_command_my_battle_allow_resize_board, &simple_bot_command::on_string_from_server, this, &bot_client_app_manager::do_my_battle_allow_resize_board );
    connect ( m_command_my_battle_allow_change_start_position, &simple_bot_command::on_string_from_server, this, &bot_client_app_manager::do_my_battle_allow_change_start_position );
    connect ( m_command_my_battle_allow_change_time, &simple_bot_command::on_string_from_server, this, &bot_client_app_manager::do_my_battle_allow_change_time );
    connect ( m_command_my_battle_allow_change_number_of_dots_to_win, &simple_bot_command::on_string_from_server, this, &bot_client_app_manager::do_my_battle_allow_change_number_of_dots_to_win );

    connect ( core_bot::client (), &bot_client_manager::on_connected, this, &bot_client_app_manager::do_connected );
    connect ( core_bot::client (), &bot_client_manager::on_disconnected, this, &bot_client_app_manager::do_disconnected );
    connect ( core_bot::client (), &bot_client_manager::on_error, this, &bot_client_app_manager::do_disconnected );
    connect ( m_timer_ping.get (), &QTimer::timeout, this, &bot_client_app_manager::do_timer_ping );
    connect ( core_bot::katagodots (), &bot_katagodots_manager::on_ready_to_play_changed, this, &bot_client_app_manager::do_bot_ready_to_play );
    connect ( core_bot::katagodots (), &bot_katagodots_manager::on_info, this, &bot_client_app_manager::do_info );
    connect ( core_bot::katagodots (), &bot_katagodots_manager::on_models_list_changed, this, &bot_client_app_manager::do_models_list );
    connect ( core_bot::katagodots (), &bot_katagodots_manager::on_selected_model_changed, this, &bot_client_app_manager::do_selected_model );
}

void bot_client_app_manager::start ()
{
    core_bot::client ()->connect ( core::settings_connection ()->bot_host, core::settings_connection ()->bot_port );
}

bool bot_client_app_manager::is_state ( bot_state state ) const
{
    return m_states.at ( state );
}

quint32 bot_client_app_manager::get_my_player_id () const
{
    return m_app_state->player_id;
}

QString bot_client_app_manager::get_page_name () const
{
    return m_app_state->current_page_name;
}

bool bot_client_app_manager::is_battle_valid () const
{
    return m_app_state->is_valid_battle ();
}

bool bot_client_app_manager::is_battle_challenges_enabled () const
{
    return m_app_state->notification_battle_challenges;
}

bool bot_client_app_manager::is_battle_demo_challenges_enabled () const
{
    return m_app_state->notification_take_demo_challenges;
}

bool bot_client_app_manager::is_battle_show_game_board () const
{
    return m_app_state->katagodots_show_game_board;
}

bool bot_client_app_manager::is_battle_in_progress () const
{
    return m_app_state->is_game_in_progress;
}

bool bot_client_app_manager::allow_rules_change_size () const
{
    return m_app_state->allow_rules_change_size;
}

bool bot_client_app_manager::allow_rules_change_start_position () const
{
    return m_app_state->allow_rules_change_start_position;
}

bool bot_client_app_manager::allow_rules_change_time () const
{
    return m_app_state->allow_rules_change_time;
}

bool bot_client_app_manager::allow_rules_change_dots_capture () const
{
    return m_app_state->allow_rules_change_dots_capture;
}

data_bot_battle_rules* bot_client_app_manager::get_battle_rules () const
{
    return m_battle_rules.get ();
}

// --------------------------------------------------------------------------------------------------------------------

void bot_client_app_manager::do_timer_ping ()
{
    m_command_ping->send_request ();
}

void bot_client_app_manager::do_connected ()
{
    m_timer_ping->start ();
}

void bot_client_app_manager::do_disconnected ()
{
    m_timer_ping->stop ();

    start ();

    update_current_state ();
}

void bot_client_app_manager::do_bot_ready_to_play ()
{
    m_command_ready->send_string ( QVariant ( core_bot::katagodots ()->is_ready_to_play () ).toString () );

    update_current_state ();
}

void bot_client_app_manager::do_info ()
{
    m_command_info->send_string ( core_bot::katagodots ()->get_info () );
}

void bot_client_app_manager::do_models_list ()
{
    QStringList list;
    for ( const QString& model_name : core_bot::katagodots ()->get_models_list () )
        list.append ( model_name );

    m_command_models_list->send_string ( list.join ( '|' ) );
}

void bot_client_app_manager::do_selected_model ()
{
    m_command_selected_model->send_string ( core_bot::katagodots ()->get_selected_model () );

    core::settings_connection ()->selected_model = core_bot::katagodots ()->get_selected_model ();
    core::settings ()->save ();
}

void bot_client_app_manager::do_set_model ( const QString& value )
{
    core_bot::katagodots ()->set_model ( value );
}

void bot_client_app_manager::do_welcome ( const QString& /*value*/ )
{
    m_command_use_text_protocol->send_request ();
    m_command_welcome->send_string ( core::settings_connection ()->bot_name );
    m_command_ready->send_string ( QVariant ( core_bot::katagodots ()->is_ready_to_play () ).toString () );
    m_command_info->send_string ( core_bot::katagodots ()->get_info () );

    do_models_list ();
    do_selected_model ();
}

void bot_client_app_manager::do_restart_katagodots ()
{
    core_bot::katagodots ()->load_config ();
    data_katagodots_config config = core_bot::katagodots ()->get_config ();

    data_bot_battle_rules* default_battle_rules = core_bot::app ()->get_battle_rules ();

    if ( config.default_board_x_size != default_battle_rules->size_width || config.default_board_y_size != default_battle_rules->size_height )
    {
        config.default_board_x_size = default_battle_rules->size_width;
        config.default_board_y_size = default_battle_rules->size_height;

        core_bot::katagodots ()->save_config ( config );
    }

    core_bot::katagodots ()->restart ();
}

void bot_client_app_manager::do_me_authenticated ()
{
    m_command_app_state->send_request ();
    m_command_my_battle_rules->send_request ();
}

void bot_client_app_manager::do_me_diconnected ()
{
    update_current_state ();
}

void bot_client_app_manager::do_app_state ( const QString& value )
{
    m_app_state->set_json ( value );

#ifdef Q_OS_WIN
    m_console_title = QString ( "%1 - %2" ).arg ( APP_PRODUCT_NAME, m_app_state->player_name );
    SetConsoleTitle ( m_console_title.toStdWString ().c_str () );
#endif

    update_current_state ();
}

void bot_client_app_manager::do_app_current_page ( const QString& value )
{
    m_app_state->current_page_name = value;

    update_current_state ();

    if ( value == "menu_main" )
    {
        m_command_app_state->send_request ();
        m_command_my_battle_rules->send_request ();
    }

    Q_EMIT on_current_page_changed ();
}

void bot_client_app_manager::do_my_battle_rules ( const QString& value )
{
    m_battle_rules->set_json ( value );

    update_current_state ();
}

void bot_client_app_manager::do_my_battle_challenges ( const QString& value )
{
    m_app_state->notification_battle_challenges = QVariant ( value ).toBool ();

    update_current_state ();
}

void bot_client_app_manager::do_my_battle_demo_challenges ( const QString& value )
{
    m_app_state->notification_take_demo_challenges = QVariant ( value ).toBool ();
}

void bot_client_app_manager::do_my_battle_show_game_board ( const QString& value )
{
    m_app_state->katagodots_show_game_board = QVariant ( value ).toBool ();
}

void bot_client_app_manager::do_my_battle_allow_resize_board ( const QString& value )
{
    m_app_state->allow_rules_change_size = QVariant ( value ).toBool ();
}

void bot_client_app_manager::do_my_battle_allow_change_start_position ( const QString& value )
{
    m_app_state->allow_rules_change_start_position = QVariant ( value ).toBool ();
}

void bot_client_app_manager::do_my_battle_allow_change_time ( const QString& value )
{
    m_app_state->allow_rules_change_time = QVariant ( value ).toBool ();
}

void bot_client_app_manager::do_my_battle_allow_change_number_of_dots_to_win ( const QString& value )
{
    m_app_state->allow_rules_change_dots_capture = QVariant ( value ).toBool ();
}

// --------------------------------------------------------------------------------------------------------------------

void bot_client_app_manager::update_current_state ()
{
    if ( core_bot::client ()->is_connected () )
    {
        if ( is_battle_in_progress () && is_battle_valid () )
        {
            update_state ( bot_state::waiting_player, false );
            update_state ( bot_state::setup_battle, false );
        }
        else
        {
            QString page_name = get_page_name ();

            update_state ( bot_state::waiting_player,   page_name == "menu_main" && is_battle_challenges_enabled () && core_bot::katagodots ()->is_ready_to_play () );
            update_state ( bot_state::setup_battle,     page_name == "setup_battle" );
            update_state ( bot_state::playing,          page_name == "multiplayer" );
        }
    }
    else
    {
        int bot_states_count = static_cast < int > ( bot_state::COUNT );
        for ( int i = 0; i < bot_states_count; i++ )
            update_state (  static_cast < bot_state > ( i ), false );
    }

    // debug_states ();
}

void bot_client_app_manager::update_state ( bot_state state, bool enabled )
{
    if ( enabled && is_state ( state ) )
        return;
    if ( !enabled && !is_state ( state ) )
        return;

    DEBUG ( QString ( "%1 [ %2 ]" ).arg ( enabled ? "start" : "stop", enum_to_string ( state ) ) );

    m_states [ state ] = enabled;

    Q_EMIT on_state_changed ( state );
}

void bot_client_app_manager::debug_states ()
{
    if ( is_state ( bot_state::waiting_player ) )
        DEBUG ( "ON  waiting for player" );
    else
        DEBUG ( "OFF waiting for player" );

    if ( is_state ( bot_state::setup_battle ) )
        DEBUG ( "ON  setup battle" );
    else
        DEBUG ( "OFF setup battle" );

    if ( is_state ( bot_state::playing ) )
        DEBUG ( "ON  playing" );
    else
        DEBUG ( "OFF playing" );
}
