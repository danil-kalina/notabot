
#include "bot_state.h"

QString enum_to_string ( bot_state command )
{
    switch ( command )
    {

    case bot_state::none:
        return "none";

    case bot_state::waiting_player:
        return "waiting_player";
    case bot_state::setup_battle:
        return "setup_battle";
    case bot_state::playing:
        return "playing";

    case bot_state::COUNT:
        return "count";

    }

    return "";
}

bot_state bot_state_to_enum ( const QString& command )
{
    if ( enum_to_string ( bot_state::none ) == command )
        return bot_state::none;

    if ( enum_to_string ( bot_state::waiting_player ) == command )
        return bot_state::waiting_player;
    if ( enum_to_string ( bot_state::setup_battle ) == command )
        return bot_state::setup_battle;
    if ( enum_to_string ( bot_state::playing ) == command )
        return bot_state::playing;

    if ( enum_to_string ( bot_state::COUNT ) == command )
        return bot_state::COUNT;

    return bot_state::none;
}
