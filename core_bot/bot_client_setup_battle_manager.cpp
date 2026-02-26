
#include "bot_client_setup_battle_manager.h"

#include "app_defines.h"

#include "core_bot.h"
#include "bot_state.h"
#include "bot_client_app_manager.h"
#include "bot_katagodots_manager.h"
#include "data_bot_battle_rules.h"
#include "data_bot_setup_battle_player_status.h"
#include "data_bot_start_position.h"

#include <QTimer>

#define DEBUG( debug ) qDebug ().noquote () << "setup_battle ::" << debug
#define WARNING( debug ) qWarning ().noquote () << "setup_battle ::" << debug

bot_client_setup_battle_manager::bot_client_setup_battle_manager ()
    : bot_client_base_manager ()
{
    app_defines::log_init ( this );

    init ();
}

bot_client_setup_battle_manager::~bot_client_setup_battle_manager ()
{
    app_defines::log_destroy ( this );
}

// --------------------------------------------------------------------------------------------------------------------

void bot_client_setup_battle_manager::init ()
{
    add_command ( m_command_setup_battle_rules = new setup_battle_rules_bot_command () );
    add_command ( m_command_setup_battle_player_status = new setup_battle_player_status_bot_command () );
    add_command ( m_command_setup_battle_player_ready = new setup_battle_player_ready_bot_command () );
    add_command ( m_command_setup_battle_start = new setup_battle_start_bot_command () );
    add_command ( m_command_setup_battle_exit = new setup_battle_exit_bot_command () );

    m_timer_send_bot_rules = std::unique_ptr < QTimer > ( new QTimer () );
    m_timer_send_bot_rules->setInterval ( 2000 );
    m_timer_send_bot_rules->setSingleShot ( true );
    m_timer_send_i_am_ready = std::unique_ptr < QTimer > ( new QTimer () );
    m_timer_send_i_am_ready->setInterval ( 1000 );
    m_timer_send_i_am_ready->setSingleShot ( true );

    m_timer_no_player_joined = std::unique_ptr < QTimer > ( new QTimer () );
    m_timer_no_player_joined->setInterval ( 15000 );
    m_timer_no_player_joined->setSingleShot ( true );
    m_timer_send_exit = std::unique_ptr < QTimer > ( new QTimer () );
    m_timer_send_exit->setInterval ( 1000 );
    m_timer_send_exit->setSingleShot ( true );

    connect ( core_bot::app (), &bot_client_app_manager::on_state_changed, this, &bot_client_setup_battle_manager::do_state_changed );
}

void bot_client_setup_battle_manager::connect_signals ()
{
    DEBUG ( "connect_signals" );

    connect ( m_command_setup_battle_rules, &simple_bot_command::on_string_from_server, this, &bot_client_setup_battle_manager::do_battle_rules );
    connect ( m_command_setup_battle_player_status, &simple_bot_command::on_string_from_server, this, &bot_client_setup_battle_manager::do_player_status );
    connect ( m_command_setup_battle_player_ready, &simple_bot_command::on_string_from_server, this, &bot_client_setup_battle_manager::do_player_ready );
    connect ( m_command_setup_battle_start, &simple_bot_command::on_string_from_server, this, &bot_client_setup_battle_manager::do_battle_start );

    connect ( m_timer_send_bot_rules.get (), &QTimer::timeout, this, &bot_client_setup_battle_manager::do_send_bot_rules );
    connect ( m_timer_send_i_am_ready.get (), &QTimer::timeout, this, &bot_client_setup_battle_manager::do_send_i_am_ready );
    connect ( m_timer_no_player_joined.get (), &QTimer::timeout, this, &bot_client_setup_battle_manager::do_no_player_joined );
    connect ( m_timer_send_exit.get (), &QTimer::timeout, this, &bot_client_setup_battle_manager::do_send_exit );
}

void bot_client_setup_battle_manager::disconnect_signals ()
{
    DEBUG ( "disconnect_signals" );

    disconnect ( m_command_setup_battle_rules, &simple_bot_command::on_string_from_server, this, &bot_client_setup_battle_manager::do_battle_rules );
    disconnect ( m_command_setup_battle_player_status, &simple_bot_command::on_string_from_server, this, &bot_client_setup_battle_manager::do_player_status );
    disconnect ( m_command_setup_battle_player_ready, &simple_bot_command::on_string_from_server, this, &bot_client_setup_battle_manager::do_player_ready );
    disconnect ( m_command_setup_battle_start, &simple_bot_command::on_string_from_server, this, &bot_client_setup_battle_manager::do_battle_start );

    disconnect ( m_timer_send_bot_rules.get (), &QTimer::timeout, this, &bot_client_setup_battle_manager::do_send_bot_rules );
    disconnect ( m_timer_send_i_am_ready.get (), &QTimer::timeout, this, &bot_client_setup_battle_manager::do_send_i_am_ready );
    disconnect ( m_timer_no_player_joined.get (), &QTimer::timeout, this, &bot_client_setup_battle_manager::do_no_player_joined );
    disconnect ( m_timer_send_exit.get (), &QTimer::timeout, this, &bot_client_setup_battle_manager::do_send_exit );
}

bool bot_client_setup_battle_manager::is_setup_battle_state () const
{
    return core_bot::app ()->is_state ( bot_state::setup_battle );
}

// --------------------------------------------------------------------------------------------------------------------

void bot_client_setup_battle_manager::do_state_changed ( bot_state state )
{
    if ( state != bot_state::setup_battle )
        return;

    if ( is_setup_battle_state () )
    {
        m_battle_rules = *core_bot::app ()->get_battle_rules ();
        m_current_battle_rules = m_battle_rules;

        if ( !m_battle_rules.use_fixed_size ||
             ( !m_battle_rules.use_fixed_size && ( m_battle_rules.size_width > 39 || m_battle_rules.size_height > 32 ) ) )
        {
            WARNING ( "infinite board size and size more 39:32 - not supported yet" );

            m_battle_rules.use_fixed_size = true;
            m_battle_rules.size_width = 19;
            m_battle_rules.size_height = 19;
        }

        connect_signals ();
        m_timer_no_player_joined->start ();
    }
    else
    {
        disconnect_signals ();
        m_timer_no_player_joined->stop ();
    }
}

void bot_client_setup_battle_manager::do_battle_rules ( const QString& value )
{
    if ( m_timer_send_bot_rules->isActive () )
        return;

    m_timer_send_i_am_ready->stop ();

    data_bot_battle_rules battle_rules;
    battle_rules.set_json ( value );

    m_current_battle_rules = battle_rules;

    bool is_acceptable = true;

    if ( battle_rules.use_fixed_size != m_battle_rules.use_fixed_size )
        is_acceptable = false;

    if ( core_bot::app ()->allow_rules_change_size () )
    {
        if ( battle_rules.size_width > 0 && battle_rules.size_height > 0 )
        {
            if ( battle_rules.size_width > m_battle_rules.size_width || battle_rules.size_height > m_battle_rules.size_height )
                is_acceptable = false;
        }
        else
            is_acceptable = false;
    }
    else
    {
        if ( battle_rules.size_width != m_battle_rules.size_width || battle_rules.size_height != m_battle_rules.size_height )
            is_acceptable = false;
    }

    if ( core_bot::app ()->allow_rules_change_start_position () )
    {
        if ( battle_rules.position == data_bot_battle_rules::start_position::COUNT )
            is_acceptable = false;
    }
    else
    {
        if ( battle_rules.position != m_battle_rules.position )
            is_acceptable = false;
    }

    if ( core_bot::app ()->allow_rules_change_time () )
    {
        if ( battle_rules.battle_time_secs < 0 )
            is_acceptable = false;
        if ( battle_rules.player_time_secs < 0 )
            is_acceptable = false;
        if ( battle_rules.turn_time_secs < 0 )
            is_acceptable = false;
    }
    else
    {
        if ( battle_rules.battle_time_secs != m_battle_rules.battle_time_secs )
            is_acceptable = false;
        if ( battle_rules.player_time_secs != m_battle_rules.player_time_secs )
            is_acceptable = false;
        if ( battle_rules.turn_time_secs != m_battle_rules.turn_time_secs )
            is_acceptable = false;
    }

    if ( core_bot::app ()->allow_rules_change_dots_capture () )
    {
        if ( battle_rules.dots_to_capture < 0 )
            is_acceptable = false;
    }
    else
    {
        if ( battle_rules.dots_to_capture != m_battle_rules.dots_to_capture )
            is_acceptable = false;
    }


    if ( battle_rules.use_capture_empty      != m_battle_rules.use_capture_empty ||
         battle_rules.use_no_draw            != m_battle_rules.use_no_draw ||
         battle_rules.use_grounding          != m_battle_rules.use_grounding ||
         battle_rules.use_free_captured_dots != m_battle_rules.use_free_captured_dots )
        is_acceptable = false;

    if ( is_acceptable )
        m_timer_send_i_am_ready->start ();
    else
    {
        m_command_setup_battle_player_ready->send_string ( QVariant ( false ).toString () );
        m_timer_send_bot_rules->start ();
    }
}

void bot_client_setup_battle_manager::do_player_status ( const QString& value )
{
    data_bot_setup_battle_player_status player_status;
    player_status.set_json ( value );

    quint32 my_player_id = core_bot::app ()->get_my_player_id ();

    if ( player_status.player_id == my_player_id )
        return;

    if ( player_status.is_in_setup_battle )
        m_timer_no_player_joined->stop ();

    // oppenent joined at least once
    if ( !m_timer_no_player_joined->isActive () )
    {
        if ( !player_status.is_in_setup_battle )
            m_timer_send_exit->start ();
        else
            m_timer_send_exit->stop ();
    }
}

void bot_client_setup_battle_manager::do_player_ready ( const QString& /*value*/ )
{
}

void bot_client_setup_battle_manager::do_send_bot_rules ()
{
    m_command_setup_battle_rules->send_string ( m_battle_rules.json () );
}

void bot_client_setup_battle_manager::do_send_i_am_ready ()
{
    m_command_setup_battle_player_ready->send_string ( QVariant ( true ).toString () );
}

void bot_client_setup_battle_manager::do_battle_start ( const QString& value )
{
    core_bot::katagodots ()->load_config ();
    data_katagodots_config config = core_bot::katagodots ()->get_config ();

    if ( config.default_board_x_size != m_current_battle_rules.size_width || config.default_board_y_size != m_current_battle_rules.size_height )
    {
        config.default_board_x_size = m_current_battle_rules.size_width;
        config.default_board_y_size = m_current_battle_rules.size_height;

        core_bot::katagodots ()->save_config ( config );
        core_bot::katagodots ()->restart ();
    }

    data_bot_start_position start_position;
    start_position.set_json ( value );

    core_bot::katagodots ()->set_battle_rules ( m_current_battle_rules );
    core_bot::katagodots ()->set_start_position ( start_position );

    if ( core_bot::app ()->is_battle_show_game_board () )
        core_bot::katagodots ()->show_board ();
}

void bot_client_setup_battle_manager::do_no_player_joined ()
{
    m_command_setup_battle_exit->send_request ();
}

void bot_client_setup_battle_manager::do_send_exit ()
{
    m_command_setup_battle_exit->send_request ();
}

// --------------------------------------------------------------------------------------------------------------------
