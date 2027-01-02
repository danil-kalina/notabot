
#include "bot_client_playing_manager.h"

#include "app_defines.h"

#include "core_bot.h"
#include "bot_state.h"
#include "bot_client_app_manager.h"
#include "bot_katagodots_manager.h"
#include "data_bot_battle_rules.h"

#include <QTimer>

#define DEBUG( debug ) qDebug ().noquote () << "playing ::" << debug
#define WARNING( debug ) qWarning ().noquote () << "playing ::" << debug

bot_client_playing_manager::bot_client_playing_manager ()
    : bot_client_base_manager ()
{
    app_defines::log_init ( this );

    init ();
}

bot_client_playing_manager::~bot_client_playing_manager ()
{
    app_defines::log_destroy ( this );
}

// --------------------------------------------------------------------------------------------------------------------

void bot_client_playing_manager::init ()
{
    add_command ( m_command_set_move = new playing_set_move_bot_command () );
    add_command ( m_command_gen_move = new playing_gen_move_bot_command () );
    add_command ( m_command_undo = new playing_undo_bot_command () );
    add_command ( m_command_resign = new playing_resign_bot_command () );
    add_command ( m_command_ground = new playing_ground_bot_command () );

    connect ( core_bot::app (), &bot_client_app_manager::on_state_changed, this, &bot_client_playing_manager::do_state_changed );
}

void bot_client_playing_manager::connect_signals ()
{
    DEBUG ( "connect_signals" );

    connect ( core_bot::katagodots (), &bot_katagodots_manager::on_move_generated, this, &bot_client_playing_manager::do_move_generated );
    connect ( core_bot::katagodots (), &bot_katagodots_manager::on_resign_generated, this, &bot_client_playing_manager::do_resign_generated );
    connect ( core_bot::katagodots (), &bot_katagodots_manager::on_ground_generated, this, &bot_client_playing_manager::do_ground_generated );

    connect ( m_command_set_move, &simple_bot_command::on_string_from_server, this, &bot_client_playing_manager::do_set_move );
    connect ( m_command_gen_move, &simple_bot_command::on_string_from_server, this, &bot_client_playing_manager::do_gen_move );
    connect ( m_command_undo, &simple_bot_command::on_request_from_server, this, &bot_client_playing_manager::do_undo );
}

void bot_client_playing_manager::disconnect_signals ()
{
    DEBUG ( "disconnect_signals" );

    disconnect ( core_bot::katagodots (), &bot_katagodots_manager::on_move_generated, this, &bot_client_playing_manager::do_move_generated );
    disconnect ( core_bot::katagodots (), &bot_katagodots_manager::on_resign_generated, this, &bot_client_playing_manager::do_resign_generated );
    disconnect ( core_bot::katagodots (), &bot_katagodots_manager::on_ground_generated, this, &bot_client_playing_manager::do_ground_generated );

    disconnect ( m_command_set_move, &simple_bot_command::on_string_from_server, this, &bot_client_playing_manager::do_set_move );
    disconnect ( m_command_gen_move, &simple_bot_command::on_string_from_server, this, &bot_client_playing_manager::do_gen_move );
    disconnect ( m_command_undo, &simple_bot_command::on_request_from_server, this, &bot_client_playing_manager::do_undo );
}

bool bot_client_playing_manager::is_playing_state () const
{
    return core_bot::app ()->is_state ( bot_state::playing );
}

// --------------------------------------------------------------------------------------------------------------------

void bot_client_playing_manager::do_state_changed ( bot_state state )
{
    if ( state != bot_state::playing )
        return;

    if ( is_playing_state () )
    {
        connect_signals ();
    }
    else
    {
        m_generated_dot.clear ();

        disconnect_signals ();
        core_bot::katagodots ()->stop_game ();
    }
}

// --------------------------------------------------------------------------------------------------------------------

void bot_client_playing_manager::do_set_move ( const QString& json )
{
    data_bot_dot dot;
    dot.set_json ( json );

    core_bot::katagodots ()->set_move ( dot );

    if ( core_bot::app ()->is_battle_show_game_board () )
        core_bot::katagodots ()->show_board ();
}

void bot_client_playing_manager::do_gen_move ( const QString& json )
{
    m_generated_dot.set_json ( json );

    core_bot::katagodots ()->gen_move ( m_generated_dot );
}

void bot_client_playing_manager::do_undo ()
{
    core_bot::katagodots ()->undo ();
}

void bot_client_playing_manager::do_move_generated ( int x, int y )
{
    if ( m_generated_dot.team_id == 0 )
        return;

    if ( core_bot::app ()->is_battle_show_game_board () )
        core_bot::katagodots ()->show_board ();

    m_generated_dot.I = x;
    m_generated_dot.J = y;

    m_command_set_move->send_string ( m_generated_dot.json () );
}

void bot_client_playing_manager::do_resign_generated ()
{
    if ( m_generated_dot.team_id == 0 )
        return;

    m_command_resign->send_request ();
}

void bot_client_playing_manager::do_ground_generated ()
{
    if ( m_generated_dot.team_id == 0 )
        return;

    m_command_ground->send_request ();
}
