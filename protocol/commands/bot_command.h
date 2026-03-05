
#ifndef BOT_COMMAND_H
#define BOT_COMMAND_H

#include <QString>

enum class bot_command
{
    none = 0,

    welcome,
    ready,
    info,
    models_list,
    selected_model,
    restart_katagodots,

    use_text_protocol,
    use_binary_protocol,

    ping,
    pong,

    me_authenticated,
    me_disconnected,

    app_state,
    app_current_page,
    my_battle_rules,
    my_battle_challenges,
    my_battle_demo_challenges,
    my_battle_show_game_board,

    my_battle_allow_resize_board,
    my_battle_allow_change_start_position,
    my_battle_allow_change_time,
    my_battle_allow_change_number_of_dots_to_win,

    player_challenge,

    setup_battle_rules,
    setup_battle_player_status,
    setup_battle_player_ready,
    setup_battle_start,
    setup_battle_exit,

    playing_set_move,
    playing_gen_move,
    playing_undo,
    playing_resign,
    playing_ground,

    COUNT
};

QString enum_to_string ( bot_command command );
int enum_to_int ( bot_command command );
bot_command bot_command_to_enum ( const QString& command );

#endif
