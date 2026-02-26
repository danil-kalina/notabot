
#include "bot_client_base_manager.h"

#include "core_bot.h"
#include "bot_client_commands_handler.h"

#include "simple_bot_command.h"

#include <QDebug>

bot_client_base_manager::bot_client_base_manager ()
	: QObject ()
{
}

bot_client_base_manager::~bot_client_base_manager ()
{
    for ( simple_bot_command* command : m_commands )
        core_bot::commands ()->del ( command );

    m_commands.clear ();
}

void bot_client_base_manager::add_command ( simple_bot_command* command )
{
    m_commands.push_back ( command );

    core_bot::commands ()->add ( command );
}
