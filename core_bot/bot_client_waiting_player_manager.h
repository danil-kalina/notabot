
#ifndef BOT_CLIENT_WAITING_PLAYER_MANAGER_H
#define BOT_CLIENT_WAITING_PLAYER_MANAGER_H

#include "bot_client_base_manager.h"
#include "common_bot_command.h"

enum class bot_state;

struct data_bot_player_challenge;

class bot_client_waiting_player_manager : public bot_client_base_manager
{
    Q_OBJECT

public:
    explicit bot_client_waiting_player_manager ();
    virtual ~bot_client_waiting_player_manager () Q_DECL_OVERRIDE;

private:
    void init ();
    void connect_signals ();
    void disconnect_signals ();
    bool is_waiting_player_state () const;

private slots:
    void do_state_changed ( bot_state state );
    void do_challenge_from_player ( const QString& value );

    void do_accept_challenge_from_player ();
    void do_decline_challenge_from_player ();

private:
    player_challenge_bot_command* m_command_player_challenge;

private:
    std::unique_ptr < data_bot_player_challenge > m_player_challenge;

    std::unique_ptr < QTimer > m_timer_accept_challenge_from_player;
    std::unique_ptr < QTimer > m_timer_decline_challenge_from_player;
    std::vector < quint32 > m_players_to_decline;

};

#endif
