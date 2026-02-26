
#include "simple_bot_command.h"

#include "bot_command.h"
#include "text_bot_command.h"
#include "binary_bot_command.h"

#include <QDataStream>

simple_bot_command::simple_bot_command ()
    : QObject ()
{
    m_command_text.reset ( new text_bot_command () );
    m_command_binary.reset ( new binary_bot_command () );
}

simple_bot_command::~simple_bot_command ()
{
}

// --------------------------------------------------------------------------------------------------------------------

int simple_bot_command::id () const
{
    return enum_to_int ( bot_command::none );
}

QString simple_bot_command::name () const
{
    return enum_to_string ( bot_command::none );
}

QString simple_bot_command::info () const
{
    return QString ( "%1 - %2" ).arg ( id () ).arg ( name () );
}

// --------------------------------------------------------------------------------------------------------------------

void simple_bot_command::use_text_protocol ()
{
    m_use_text_protocol = true;
}

void simple_bot_command::use_bin_protocol ()
{
    m_use_text_protocol = false;
}

// --------------------------------------------------------------------------------------------------------------------

void simple_bot_command::send ( qintptr descriptor )
{
    if ( m_use_text_protocol )
        send_text ( descriptor );
    else
        send_bin ( descriptor );
}

void simple_bot_command::send ( bool is_text_protocol, qintptr descriptor )
{
    if ( is_text_protocol )
        send_text ( descriptor );
    else
        send_bin ( descriptor );
}

void simple_bot_command::send_text ( qintptr descriptor )
{
    m_command_text->descriptor = descriptor;
    Q_EMIT on_send_text ( *m_command_text.get () );
}

void simple_bot_command::send_bin ( qintptr descriptor )
{
    m_command_binary->descriptor = descriptor;
    Q_EMIT on_send_bin ( *m_command_binary.get () );
}

void simple_bot_command::receive ( const text_bot_command& command )
{
    Q_EMIT on_from_server ();

    if ( command.descriptor < 0 )
        return;

    Q_EMIT on_from_client ( command.descriptor );
}

void simple_bot_command::receive ( const binary_bot_command& command )
{
    Q_EMIT on_from_server ();

    if ( command.descriptor < 0 )
        return;

    Q_EMIT on_from_client ( command.descriptor );
}

void simple_bot_command::parse ( binary_bot_command& command )
{
    command.data_string = QString ( "%1 bytes" ).arg ( command.data.size () );
}

// --------------------------------------------------------------------------------------------------------------------

void simple_bot_command::setup_stream ( QDataStream& stream )
{
    stream.setVersion ( QDataStream::Qt_6_0 );
}
