
#include "bot_command.h"

QString enum_to_string ( bot_command command )
{
    switch ( command )
    {

    case bot_command::none:
        return "none";

    case bot_command::welcome:
        return "welcome";
    case bot_command::ready:
        return "ready";
    case bot_command::info:
        return "info";
    case bot_command::models_list:
        return "models_list";
    case bot_command::selected_model:
        return "selected_model";
    case bot_command::restart_katagodots:
        return "restart_katagodots";

    case bot_command::use_text_protocol:
        return "use_text_protocol";
    case bot_command::use_binary_protocol:
        return "use_binary_protocol";

    case bot_command::ping:
        return "ping";
    case bot_command::pong:
        return "pong";

    case bot_command::me_authenticated:
        return "me_authenticated";
    case bot_command::me_disconnected:
        return "me_disconnected";

    case bot_command::app_state:
        return "app_state";
    case bot_command::app_current_page:
        return "app_current_page";
    case bot_command::my_battle_rules:
        return "my_battle_rules";
    case bot_command::my_battle_challenges:
        return "my_battle_challenges";
    case bot_command::my_battle_demo_challenges:
        return "my_battle_demo_challenges";
    case bot_command::my_battle_show_game_board:
        return "my_battle_show_game_board";

    case bot_command::my_battle_allow_resize_board:
        return "my_battle_allow_resize_board";
    case bot_command::my_battle_allow_change_start_position:
        return "my_battle_allow_change_start_position";
    case bot_command::my_battle_allow_change_time:
        return "my_battle_allow_change_time";
    case bot_command::my_battle_allow_change_number_of_dots_to_win:
        return "my_battle_allow_change_number_of_dots_to_win";

    case bot_command::player_challenge:
        return "player_challenge";

    case bot_command::setup_battle_rules:
        return "setup_battle_rules";
    case bot_command::setup_battle_player_status:
        return "setup_battle_player_status";
    case bot_command::setup_battle_player_ready:
        return "setup_battle_player_ready";
    case bot_command::setup_battle_start:
        return "setup_battle_start";
    case bot_command::setup_battle_exit:
        return "setup_battle_exit";

    case bot_command::playing_set_move:
        return "playing_set_move";
    case bot_command::playing_gen_move:
        return "playing_gen_move";
    case bot_command::playing_undo:
        return "playing_undo";
    case bot_command::playing_resign:
        return "playing_resign";
    case bot_command::playing_ground:
        return "playing_ground";

    case bot_command::COUNT:
        return "count";

    }

    return "";
}

int enum_to_int ( bot_command command )
{
    return static_cast < int > ( command );
}

bot_command bot_command_to_enum ( const QString& command )
{
    if ( enum_to_string ( bot_command::welcome ) == command )
        return bot_command::welcome;
    if ( enum_to_string ( bot_command::ready ) == command )
        return bot_command::ready;
    if ( enum_to_string ( bot_command::info ) == command )
        return bot_command::info;
    if ( enum_to_string ( bot_command::models_list ) == command )
        return bot_command::models_list;
    if ( enum_to_string ( bot_command::selected_model ) == command )
        return bot_command::selected_model;
    if ( enum_to_string ( bot_command::restart_katagodots ) == command )
        return bot_command::restart_katagodots;

    if ( enum_to_string ( bot_command::use_text_protocol ) == command )
        return bot_command::use_text_protocol;
    if ( enum_to_string ( bot_command::use_binary_protocol ) == command )
        return bot_command::use_binary_protocol;

    if ( enum_to_string ( bot_command::ping ) == command )
        return bot_command::ping;
    if ( enum_to_string ( bot_command::pong ) == command )
        return bot_command::pong;

    if ( enum_to_string ( bot_command::me_authenticated ) == command )
        return bot_command::me_authenticated;
    if ( enum_to_string ( bot_command::me_disconnected ) == command )
        return bot_command::me_disconnected;

    if ( enum_to_string ( bot_command::app_state ) == command )
        return bot_command::app_state;
    if ( enum_to_string ( bot_command::app_current_page ) == command )
        return bot_command::app_current_page;
    if ( enum_to_string ( bot_command::my_battle_rules ) == command )
        return bot_command::my_battle_rules;
    if ( enum_to_string ( bot_command::my_battle_challenges ) == command )
        return bot_command::my_battle_challenges;
    if ( enum_to_string ( bot_command::my_battle_demo_challenges ) == command )
        return bot_command::my_battle_demo_challenges;
    if ( enum_to_string ( bot_command::my_battle_show_game_board ) == command )
        return bot_command::my_battle_show_game_board;

    if ( enum_to_string ( bot_command::my_battle_allow_resize_board ) == command )
        return bot_command::my_battle_allow_resize_board;
    if ( enum_to_string ( bot_command::my_battle_allow_change_start_position ) == command )
        return bot_command::my_battle_allow_change_start_position;
    if ( enum_to_string ( bot_command::my_battle_allow_change_time ) == command )
        return bot_command::my_battle_allow_change_time;
    if ( enum_to_string ( bot_command::my_battle_allow_change_number_of_dots_to_win ) == command )
        return bot_command::my_battle_allow_change_number_of_dots_to_win;

    if ( enum_to_string ( bot_command::player_challenge ) == command )
        return bot_command::player_challenge;

    if ( enum_to_string ( bot_command::setup_battle_rules ) == command )
        return bot_command::setup_battle_rules;
    if ( enum_to_string ( bot_command::setup_battle_player_status ) == command )
        return bot_command::setup_battle_player_status;
    if ( enum_to_string ( bot_command::setup_battle_player_ready ) == command )
        return bot_command::setup_battle_player_ready;
    if ( enum_to_string ( bot_command::setup_battle_start ) == command )
        return bot_command::setup_battle_start;
    if ( enum_to_string ( bot_command::setup_battle_exit ) == command )
        return bot_command::setup_battle_exit;

    if ( enum_to_string ( bot_command::playing_set_move ) == command )
        return bot_command::playing_set_move;
    if ( enum_to_string ( bot_command::playing_gen_move ) == command )
        return bot_command::playing_gen_move;
    if ( enum_to_string ( bot_command::playing_undo ) == command )
        return bot_command::playing_undo;
    if ( enum_to_string ( bot_command::playing_resign ) == command )
        return bot_command::playing_resign;
    if ( enum_to_string ( bot_command::playing_ground ) == command )
        return bot_command::playing_ground;

    if ( enum_to_string ( bot_command::COUNT ) == command )
        return bot_command::COUNT;

    return bot_command::none;
}
