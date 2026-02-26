
#ifndef BOT_STATE_H
#define BOT_STATE_H

#include <QString>

enum class bot_state
{
    none = 0,

    waiting_player,
    setup_battle,
    playing,

    COUNT
};

QString enum_to_string ( bot_state command );
bot_state bot_state_to_enum ( const QString& command );

#endif
