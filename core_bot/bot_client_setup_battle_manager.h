
#ifndef BOT_CLIENT_SETUP_BATTLE_MANAGER_H
#define BOT_CLIENT_SETUP_BATTLE_MANAGER_H

#include "bot_client_base_manager.h"
#include "common_bot_command.h"
#include "data_bot_battle_rules.h"

enum class bot_state;

class bot_client_setup_battle_manager : public bot_client_base_manager
{
    Q_OBJECT

public:
    explicit bot_client_setup_battle_manager ();
    virtual ~bot_client_setup_battle_manager () Q_DECL_OVERRIDE;

private:
    void init ();
    void connect_signals ();
    void disconnect_signals ();
    bool is_setup_battle_state () const;

private slots:
    void do_state_changed ( bot_state state );
    void do_battle_rules ( const QString& value );
    void do_player_status ( const QString& value );
    void do_player_ready ( const QString& value );
    void do_send_bot_rules ();
    void do_send_i_am_ready ();
    void do_battle_start ( const QString& value );
    void do_no_player_joined ();
    void do_send_exit ();

private:
    setup_battle_rules_bot_command* m_command_setup_battle_rules;
    setup_battle_player_status_bot_command* m_command_setup_battle_player_status;
    setup_battle_player_ready_bot_command* m_command_setup_battle_player_ready;
    setup_battle_start_bot_command* m_command_setup_battle_start;
    setup_battle_exit_bot_command* m_command_setup_battle_exit;

private:
    std::unique_ptr < QTimer > m_timer_send_bot_rules;
    std::unique_ptr < QTimer > m_timer_send_i_am_ready;

    std::unique_ptr < QTimer > m_timer_no_player_joined;
    std::unique_ptr < QTimer > m_timer_send_exit;

    data_bot_battle_rules m_battle_rules;
    data_bot_battle_rules m_current_battle_rules;

};

#endif
