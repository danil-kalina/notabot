
#ifndef CORE_BOT_H
#define CORE_BOT_H

class bot_client_manager;
class bot_client_commands_handler;

class bot_client_app_manager;
class bot_client_setup_battle_manager;
class bot_client_waiting_player_manager;
class bot_client_playing_manager;

class bot_katagodots_manager;

namespace core_bot
{
    void initialize ();
    void destroy ();

    bot_client_manager* client ();
    bot_client_commands_handler* commands ();

    bot_katagodots_manager* katagodots ();

    bot_client_app_manager* app ();
    bot_client_setup_battle_manager* setup_battle ();
    bot_client_waiting_player_manager* waiting_player ();
    bot_client_playing_manager* playing ();

    extern bot_client_manager* g_bot_client_manager;

    extern bot_katagodots_manager* g_bot_katagodots_manager;

    extern bot_client_app_manager* g_bot_client_app_manager;
    extern bot_client_setup_battle_manager* g_bot_client_setup_battle_manager;
    extern bot_client_waiting_player_manager* g_bot_client_waiting_player_manager;
    extern bot_client_playing_manager* g_bot_client_playing_manager;

};

#endif
