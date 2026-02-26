
#include "bot_client_waiting_player_manager.h"

#include "app_defines.h"

#include "core_bot.h"
#include "bot_state.h"
#include "bot_client_app_manager.h"

#include "data_bot_player_challenge.h"

#include <QTimer>

#define DEBUG( debug ) qDebug ().noquote () << "waiting_player ::" << debug
#define WARNING( debug ) qWarning ().noquote () << "waiting_player ::" << debug

bot_client_waiting_player_manager::bot_client_waiting_player_manager ()
    : bot_client_base_manager ()
{
    app_defines::log_init ( this );

    init ();
}

bot_client_waiting_player_manager::~bot_client_waiting_player_manager ()
{
    app_defines::log_destroy ( this );
}

// --------------------------------------------------------------------------------------------------------------------

void bot_client_waiting_player_manager::init ()
{
    add_command ( m_command_player_challenge = new player_challenge_bot_command () );

    m_player_challenge = std::unique_ptr < data_bot_player_challenge > ( new data_bot_player_challenge () );

    m_timer_accept_challenge_from_player = std::unique_ptr < QTimer > ( new QTimer () );
    m_timer_accept_challenge_from_player->setInterval ( 500 );
    m_timer_accept_challenge_from_player->setSingleShot ( true );

    m_timer_decline_challenge_from_player = std::unique_ptr < QTimer > ( new QTimer () );
    m_timer_decline_challenge_from_player->setInterval ( 100 );
    m_timer_decline_challenge_from_player->setSingleShot ( true );

    connect ( core_bot::app (), &bot_client_app_manager::on_state_changed, this, &bot_client_waiting_player_manager::do_state_changed );
}

void bot_client_waiting_player_manager::connect_signals ()
{
    DEBUG ( "connect_signals" );

    connect ( m_command_player_challenge, &simple_bot_command::on_string_from_server, this, &bot_client_waiting_player_manager::do_challenge_from_player );

    connect ( m_timer_accept_challenge_from_player.get (), &QTimer::timeout, this, &bot_client_waiting_player_manager::do_accept_challenge_from_player );
    connect ( m_timer_decline_challenge_from_player.get (), &QTimer::timeout, this, &bot_client_waiting_player_manager::do_decline_challenge_from_player );
}

void bot_client_waiting_player_manager::disconnect_signals ()
{
    DEBUG ( "disconnect_signals" );

    disconnect ( m_command_player_challenge, &simple_bot_command::on_string_from_server, this, &bot_client_waiting_player_manager::do_challenge_from_player );

    disconnect ( m_timer_accept_challenge_from_player.get (), &QTimer::timeout, this, &bot_client_waiting_player_manager::do_accept_challenge_from_player );
    disconnect ( m_timer_decline_challenge_from_player.get (), &QTimer::timeout, this, &bot_client_waiting_player_manager::do_decline_challenge_from_player );
}

bool bot_client_waiting_player_manager::is_waiting_player_state () const
{
    return core_bot::app ()->is_state ( bot_state::waiting_player );
}

// --------------------------------------------------------------------------------------------------------------------

void bot_client_waiting_player_manager::do_state_changed ( bot_state state )
{
    if ( state != bot_state::waiting_player )
        return;

    if ( is_waiting_player_state () )
    {
        connect_signals ();
    }
    else
    {
        disconnect_signals ();
    }
}

void bot_client_waiting_player_manager::do_challenge_from_player ( const QString& value )
{
    data_bot_player_challenge player_challenge;
    player_challenge.set_json ( value );

    auto decline_challenge = [ this, &player_challenge ] ()
    {
        m_players_to_decline.push_back ( player_challenge.player_id );

        if ( !m_timer_decline_challenge_from_player->isActive () )
            m_timer_decline_challenge_from_player->start ();
    };

    if ( player_challenge.is_demo && !core_bot::app ()->is_battle_demo_challenges_enabled () )
    {
        decline_challenge ();
        return;
    }

    if ( !m_timer_accept_challenge_from_player->isActive () )
    {
        m_player_challenge->set_json ( value );
        m_timer_accept_challenge_from_player->start ();
    }
    else
    {
        decline_challenge ();
    }
}

// --------------------------------------------------------------------------------------------------------------------

void bot_client_waiting_player_manager::do_accept_challenge_from_player ()
{
    m_command_player_challenge->send_string ( QString ( "%1|%2" ).arg ( m_player_challenge->player_id ).arg ( true ) );

    m_player_challenge->clear ();
}

void bot_client_waiting_player_manager::do_decline_challenge_from_player ()
{
    for ( quint32 player_id : m_players_to_decline )
        m_command_player_challenge->send_string ( QString ( "%1|%2" ).arg ( player_id ).arg ( false ) );

    m_players_to_decline.clear ();
}

// --------------------------------------------------------------------------------------------------------------------
