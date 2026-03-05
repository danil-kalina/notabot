
#ifndef BOT_COMMAND_COMMON_H
#define BOT_COMMAND_COMMON_H

#include "bot_command.h"
#include "simple_bot_command_template.h"

typedef simple_bot_command_template < bot_command::welcome > welcome_bot_command;
typedef simple_bot_command_template < bot_command::ready > ready_bot_command;
typedef simple_bot_command_template < bot_command::info > info_bot_command;
typedef simple_bot_command_template < bot_command::models_list > models_list_bot_command;
typedef simple_bot_command_template < bot_command::selected_model > selected_model_bot_command;
typedef simple_bot_command_template < bot_command::restart_katagodots > restart_katagodots_command;

typedef simple_bot_command_template < bot_command::use_text_protocol > use_text_protocol_bot_command;
typedef simple_bot_command_template < bot_command::use_binary_protocol > use_binary_protocol_bot_command;

typedef simple_bot_command_template < bot_command::ping > ping_bot_command;
typedef simple_bot_command_template < bot_command::pong > pong_bot_command;

typedef simple_bot_command_template < bot_command::me_authenticated > me_authenticated_bot_command;
typedef simple_bot_command_template < bot_command::me_disconnected > me_diconnected_bot_command;

typedef simple_bot_command_template < bot_command::app_state > app_state_bot_command;
typedef simple_bot_command_template < bot_command::app_current_page > app_current_page_bot_command;
typedef simple_bot_command_template < bot_command::my_battle_rules > my_battle_rules_bot_command;
typedef simple_bot_command_template < bot_command::my_battle_challenges > my_battle_challenges_bot_command;
typedef simple_bot_command_template < bot_command::my_battle_demo_challenges > my_battle_demo_challenges_bot_command;
typedef simple_bot_command_template < bot_command::my_battle_show_game_board > my_battle_show_game_board_bot_command;

typedef simple_bot_command_template < bot_command::my_battle_allow_resize_board > my_battle_allow_resize_board_bot_command;
typedef simple_bot_command_template < bot_command::my_battle_allow_change_start_position > my_battle_allow_change_start_position_bot_command;
typedef simple_bot_command_template < bot_command::my_battle_allow_change_time > my_battle_allow_change_time_bot_command;
typedef simple_bot_command_template < bot_command::my_battle_allow_change_number_of_dots_to_win > my_battle_allow_change_number_of_dots_to_win_bot_command;

typedef simple_bot_command_template < bot_command::player_challenge > player_challenge_bot_command;

typedef simple_bot_command_template < bot_command::setup_battle_rules > setup_battle_rules_bot_command;
typedef simple_bot_command_template < bot_command::setup_battle_player_status > setup_battle_player_status_bot_command;
typedef simple_bot_command_template < bot_command::setup_battle_player_ready > setup_battle_player_ready_bot_command;
typedef simple_bot_command_template < bot_command::setup_battle_start > setup_battle_start_bot_command;
typedef simple_bot_command_template < bot_command::setup_battle_exit > setup_battle_exit_bot_command;

typedef simple_bot_command_template < bot_command::playing_set_move > playing_set_move_bot_command;
typedef simple_bot_command_template < bot_command::playing_gen_move > playing_gen_move_bot_command;
typedef simple_bot_command_template < bot_command::playing_undo > playing_undo_bot_command;
typedef simple_bot_command_template < bot_command::playing_resign > playing_resign_bot_command;
typedef simple_bot_command_template < bot_command::playing_ground > playing_ground_bot_command;

#endif
