
#include "core_bot.h"

#include "bot_client_manager.h"
#include "bot_client_commands_handler.h"
#include "bot_client_app_manager.h"
#include "bot_client_setup_battle_manager.h"
#include "bot_client_waiting_player_manager.h"
#include "bot_client_playing_manager.h"
#include "bot_katagodots_manager.h"

#include "common_bot_hash.h"

#include "core.h"
#include "app_settings_connection.h"

namespace core_bot
{

void initialize ()
{
    common_bot_hash::secret_sentence = core::settings_connection ()->bot_secret_sentence;

    g_bot_client_manager = new bot_client_manager ();

    g_bot_katagodots_manager = new bot_katagodots_manager ();

    g_bot_client_app_manager = new bot_client_app_manager ();
    g_bot_client_setup_battle_manager = new bot_client_setup_battle_manager ();
    g_bot_client_waiting_player_manager = new bot_client_waiting_player_manager ();
    g_bot_client_playing_manager = new bot_client_playing_manager ();

    g_bot_client_manager->add_hidden_command ( bot_command::ping );
    g_bot_client_manager->add_hidden_command ( bot_command::pong );

    g_bot_katagodots_manager->start ();
    g_bot_katagodots_manager->restart ();
}

void destroy ()
{
    delete g_bot_client_playing_manager;
    delete g_bot_client_waiting_player_manager;
    delete g_bot_client_setup_battle_manager;
    delete g_bot_client_app_manager;

    delete g_bot_katagodots_manager;

    delete g_bot_client_manager;
}

bot_client_manager* client () { return g_bot_client_manager; }
bot_client_commands_handler* commands () { return g_bot_client_manager->commands (); }

bot_katagodots_manager* katagodots () { return g_bot_katagodots_manager; }

bot_client_app_manager* app () { return g_bot_client_app_manager; }
bot_client_setup_battle_manager* setup_battle () { return g_bot_client_setup_battle_manager; }
bot_client_waiting_player_manager* waiting_player () { return g_bot_client_waiting_player_manager; }
bot_client_playing_manager* playing () { return g_bot_client_playing_manager; }

bot_client_manager* g_bot_client_manager = nullptr;

bot_katagodots_manager* g_bot_katagodots_manager = nullptr;

bot_client_app_manager* g_bot_client_app_manager = nullptr;
bot_client_setup_battle_manager* g_bot_client_setup_battle_manager = nullptr;
bot_client_waiting_player_manager* g_bot_client_waiting_player_manager = nullptr;
bot_client_playing_manager* g_bot_client_playing_manager = nullptr;

}
