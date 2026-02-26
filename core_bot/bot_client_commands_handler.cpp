
#include "bot_client_commands_handler.h"

#include "bot_client_manager.h"
#include "simple_bot_command.h"
#include "text_bot_command.h"
#include "binary_bot_command.h"

#include <QDebug>

#define DEBUG( debug ) qDebug ().noquote () << "bot_commands ::" << debug
#define WARNING( debug ) qWarning ().noquote () << "bot_commands ::" << debug

bot_client_commands_handler::bot_client_commands_handler ( bot_client_manager* manager )
    : QObject ()
    , m_manager ( manager )
{
    populate_commands ();
}

bot_client_commands_handler::~bot_client_commands_handler ()
{
}

// --------------------------------------------------------------------------------------------------------------------

void bot_client_commands_handler::add ( simple_bot_command* command )
{
    DEBUG ( "add" << command->info () );

    int id = command->id ();

    if ( contains ( id ) )
    {
        WARNING ( "already contains command:" << command->info () );
        return;
    }

    if ( id < 0 || id >= c_max_commands_count )
    {
        WARNING ( "id is out of range:" << command->info () );
        return;
    }

    m_commands [ id ] = command;

    connect ( command, &simple_bot_command::on_send_text, this, &bot_client_commands_handler::do_send_text, Qt::DirectConnection );
    connect ( command, &simple_bot_command::on_send_bin, this, &bot_client_commands_handler::do_send_bin, Qt::DirectConnection );
}

void bot_client_commands_handler::del ( simple_bot_command* command )
{
    DEBUG ( "delete" << command->info () );

    int id = command->id ();

    if ( !contains ( id ) )
    {
        WARNING ( "there is no such command:" << command->info () );
        return;
    }

    disconnect ( command, &simple_bot_command::on_send_text, this, &bot_client_commands_handler::do_send_text );
    disconnect ( command, &simple_bot_command::on_send_bin, this, &bot_client_commands_handler::do_send_bin );

    delete m_commands [ id ];

    m_commands [ id ] = nullptr;
}

bool bot_client_commands_handler::contains ( const text_bot_command& data )
{
    int id = m_command_name_to_index [ data.name ];
    return contains ( id );
}

bool bot_client_commands_handler::contains ( const binary_bot_command& data )
{
    int id = m_command_name_to_index [ data.name ];
    return contains ( id );
}

int bot_client_commands_handler::id ( const QString& name )
{
    return m_command_name_to_index [ name ];
}

QString bot_client_commands_handler::name ( int id )
{
    if ( !contains ( id ) )
        return "";

    return m_commands [ id ]->name ();
}

bool bot_client_commands_handler::contains ( int id ) const
{
    if ( id < 0 || id >= c_max_commands_count )
        return false;

    return m_commands [ id ];
}

void bot_client_commands_handler::populate_commands ()
{
    int length = static_cast < int > ( bot_command::COUNT );

    for ( int i = 0; i < length; i++ )
    {
        m_commands [ i ] = nullptr;
        m_command_name_to_index [ enum_to_string ( static_cast < bot_command > ( i ) ) ] = i;
    }
}

// --------------------------------------------------------------------------------------------------------------------

void bot_client_commands_handler::do_send_text ( const text_bot_command& data )
{
    m_manager->send_data ( data );
}

void bot_client_commands_handler::do_send_bin ( const binary_bot_command& data )
{
    m_manager->send_data ( data );
}

// --------------------------------------------------------------------------------------------------------------------

void bot_client_commands_handler::receive ( const text_bot_command& data )
{
    int id = m_command_name_to_index [ data.name ];

    if ( !contains ( id ) )
    {
        WARNING ( "unknown command:" << data.message () );
        return;
    }

    m_commands [ id ]->receive ( data );
}

void bot_client_commands_handler::receive ( const binary_bot_command& data )
{
    int id = m_command_name_to_index [ data.name ];

    if ( !contains ( id ) )
    {
        WARNING ( "unknown command:" << data.name );
        return;
    }

    m_commands [ id ]->receive ( data );
}

void bot_client_commands_handler::parse ( binary_bot_command& data )
{
    if ( !contains ( data ) )
    {
        WARNING ( "ERROR --- Unknown command:" << data.name );
        return;
    }

    m_commands [ id ( data.name ) ]->parse ( data );
}

// --------------------------------------------------------------------------------------------------------------------
