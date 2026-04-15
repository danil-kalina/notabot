
#ifndef BOT_CLIENT_APP_MANAGER_H
#define BOT_CLIENT_APP_MANAGER_H

#include "bot_client_base_manager.h"
#include "common_bot_command.h"

struct data_bot_app_state;
struct data_bot_battle_rules;

enum class bot_state;

class bot_client_app_manager : public bot_client_base_manager
{
    Q_OBJECT

public:
    explicit bot_client_app_manager ();
    virtual ~bot_client_app_manager () Q_DECL_OVERRIDE;

    void start ();

    bool is_state ( bot_state state ) const;

    quint32 get_my_player_id () const;
    QString get_page_name () const;

    bool is_battle_valid () const;
    bool is_battle_challenges_enabled () const;
    bool is_battle_demo_challenges_enabled () const;
    bool is_battle_show_game_board () const;
    bool is_battle_in_progress () const;

    bool allow_rules_change_size () const;
    bool allow_rules_change_start_position () const;
    bool allow_rules_change_time () const;
    bool allow_rules_change_dots_capture () const;

    data_bot_battle_rules* get_battle_rules () const;

signals:
    void on_current_page_changed ();
    void on_state_changed ( bot_state state );

private:
    void init ();

private slots:
    void do_timer_ping ();
    void do_connected ();
    void do_disconnected ();
    void do_bot_ready_to_play ();
    void do_info ();
    void do_models_list ();
    void do_selected_model ();
    void do_set_model ( const QString& value );

    void do_welcome ( const QString& value );
    void do_restart_katagodots ();
    void do_me_authenticated ();
    void do_me_diconnected ();
    void do_app_state ( const QString& value );
    void do_app_current_page ( const QString& value );
    void do_my_battle_rules ( const QString& value );
    void do_my_battle_challenges ( const QString& value );
    void do_my_battle_demo_challenges ( const QString& value );
    void do_my_battle_show_game_board ( const QString& value );

    void do_my_battle_allow_resize_board ( const QString& value );
    void do_my_battle_allow_change_start_position ( const QString& value );
    void do_my_battle_allow_change_time ( const QString& value );
    void do_my_battle_allow_change_number_of_dots_to_win ( const QString& value );

private:
    void update_current_state ();
    void update_state ( bot_state state, bool enabled );

    void debug_states ();

private:
    welcome_bot_command* m_command_welcome;
    ready_bot_command* m_command_ready;
    info_bot_command* m_command_info;
    models_list_bot_command* m_command_models_list;
    selected_model_bot_command* m_command_selected_model;
    restart_katagodots_command* m_command_restart_katagodots;

    use_text_protocol_bot_command* m_command_use_text_protocol;
    use_binary_protocol_bot_command* m_command_use_binary_protocol;

    ping_bot_command* m_command_ping;
    pong_bot_command* m_command_pong;

    me_authenticated_bot_command* m_command_me_authenticated;
    me_diconnected_bot_command* m_command_me_diconnected;

    app_state_bot_command* m_command_app_state;
    app_current_page_bot_command* m_command_app_current_page;
    my_battle_rules_bot_command* m_command_my_battle_rules;
    my_battle_challenges_bot_command* m_command_my_battle_challenges;
    my_battle_demo_challenges_bot_command* m_command_my_battle_demo_challenges;
    my_battle_show_game_board_bot_command* m_command_my_battle_show_game_board;

    my_battle_allow_resize_board_bot_command* m_command_my_battle_allow_resize_board;
    my_battle_allow_change_start_position_bot_command* m_command_my_battle_allow_change_start_position;
    my_battle_allow_change_time_bot_command* m_command_my_battle_allow_change_time;
    my_battle_allow_change_number_of_dots_to_win_bot_command* m_command_my_battle_allow_change_number_of_dots_to_win;

    std::unique_ptr < QTimer > m_timer_ping;

private:
    std::map < bot_state, bool > m_states;

    std::unique_ptr < data_bot_app_state > m_app_state;
    std::unique_ptr < data_bot_battle_rules > m_battle_rules;

    QString m_console_title;

};

#endif
