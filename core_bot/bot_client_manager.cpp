
#include "bot_client_manager.h"

#include "bot_client_commands_handler.h"

#include "text_bot_command.h"
#include "binary_bot_command.h"

#include "app_defines.h"

#include <QtWebSockets/QWebSocket>
#include <QDebug>

#define DEBUG( debug ) qDebug ().noquote ()     << "<----->" << debug
#define WARNING( debug ) qWarning ().noquote () << "<----->" << debug
#define DEBUG_R( debug ) qDebug ().noquote ()   << "<- R ->" << debug
#define DEBUG_S( debug ) qDebug ().noquote ()   << "<- S ->" << debug

bot_client_manager::bot_client_manager ()
    : QObject ()
{
    app_defines::log_init ( this );

    init ();
}

bot_client_manager::~bot_client_manager ()
{
    destroy ();

    app_defines::log_destroy ( this );
}

// --------------------------------------------------------------------------------------------------------------------

void bot_client_manager::init ()
{
    m_socket = std::unique_ptr < QWebSocket > ( new QWebSocket () );
    m_commands = std::unique_ptr < bot_client_commands_handler > ( new bot_client_commands_handler ( this ) );

    QAbstractSocket::connect ( m_socket.get (), &QWebSocket::connected, this, &bot_client_manager::do_socket_connected );
    QAbstractSocket::connect ( m_socket.get (), &QWebSocket::disconnected, this, &bot_client_manager::do_socket_disconnected );
    QAbstractSocket::connect ( m_socket.get (), &QWebSocket::textMessageReceived, this, &bot_client_manager::do_text_message);
    QAbstractSocket::connect ( m_socket.get (), &QWebSocket::binaryMessageReceived, this, &bot_client_manager::do_binary_message );
    QAbstractSocket::connect ( m_socket.get (), SIGNAL ( error(QAbstractSocket::SocketError) ), this, SLOT ( do_socket_error(QAbstractSocket::SocketError) ) );
}

void bot_client_manager::destroy ()
{
    if ( m_socket->state () != QAbstractSocket::UnconnectedState )
        m_socket->abort ();
}

void bot_client_manager::add_hidden_command ( bot_command command )
{
    m_hidden_commands.push_back ( enum_to_int ( command ) );
}

void bot_client_manager::connect ( const QString& host, const QString& port )
{
    if ( !is_socket_disconnected () )
        abort ();

    QUrl url = QUrl ( QString ( "ws://%1:%2" ).arg ( host, port ) );

    DEBUG ( "connecting" << url.toString () );

    Q_EMIT on_connecting ();

    m_socket->open ( url );
}

void bot_client_manager::disconnect ()
{
    if ( m_socket->state () != QAbstractSocket::UnconnectedState )
        m_socket->close ();
}

void bot_client_manager::abort ()
{
    m_socket->abort ();
}

void bot_client_manager::send_data ( const text_bot_command& data )
{
    if ( !contains_hidden ( m_commands->id ( data.name ) ) )
    {
        if ( data.body.isEmpty () )
            DEBUG_S ( data.name );
        else
            DEBUG_S ( data.name << ":" << data.body );
    }

    if ( m_socket->sendTextMessage ( data.message () ) <= 0 )
    {
        if ( data.body.isEmpty () )
            DEBUG ( "not sent" << data.name );
        else
            DEBUG ( "not sent" << data.name << ":" << data.body );
    }
}

void bot_client_manager::send_data ( const binary_bot_command& data )
{
    if ( !contains_hidden ( m_commands->id ( data.name ) ) )
    {
        if ( data.data_string.isEmpty () )
            DEBUG_S ( data.name );
        else
            DEBUG_S ( data.name << ":" << data.data_string );
    }

    if ( m_socket->sendBinaryMessage ( data.data ) != data.data.size () )
    {
        if ( data.data_string.isEmpty () )
            DEBUG ( "not sent" << data.name );
        else
            DEBUG ( "not sent" << data.name << ":" << data.data_string );
    }
}

// --------------------------------------------------------------------------------------------------------------------

bool bot_client_manager::is_connected ()
{
    return m_is_connected;
}

bool bot_client_manager::is_disconnected ()
{
    return m_is_disconnected;
}

bool bot_client_manager::is_socket_connected ()
{
    return m_socket->state () == QAbstractSocket::ConnectedState;
}

bool bot_client_manager::is_socket_disconnected ()
{
    return m_socket->state () == QAbstractSocket::UnconnectedState;
}

// --------------------------------------------------------------------------------------------------------------------

void bot_client_manager::do_socket_connected ()
{
    DEBUG ( "connected" );

    m_is_connected = is_socket_connected ();
    m_is_disconnected = is_socket_disconnected ();

    Q_EMIT on_connected ();
}

void bot_client_manager::do_socket_disconnected ()
{
    DEBUG ( "disconnected" );

    m_is_connected = false;
    m_is_disconnected = true;

    Q_EMIT on_disconnected ();
}

void bot_client_manager::do_socket_error ( QAbstractSocket::SocketError error )
{
    DEBUG ( "error:" << m_socket->errorString () );

    m_is_connected = is_socket_connected ();
    m_is_disconnected = is_socket_disconnected ();

    if ( error == QAbstractSocket::ConnectionRefusedError || error == QAbstractSocket::HostNotFoundError || error == QAbstractSocket::SocketTimeoutError )
        Q_EMIT on_error ();
}

void bot_client_manager::do_text_message ( QString message )
{
    text_bot_command data ( message );

    if ( !check_command ( data ) )
        return;

    if ( !contains_hidden ( m_commands->id ( data.name ) ) )
        DEBUG_R ( data.name );

    m_commands->receive ( data );
}

void bot_client_manager::do_binary_message ( QByteArray message )
{
    binary_bot_command data ( message );

    if ( !check_command ( data ) )
        return;

    m_commands->parse ( data );

    if ( !contains_hidden ( m_commands->id ( data.name ) ) )
        DEBUG_R ( data.name );

    m_commands->receive ( data );
}

// --------------------------------------------------------------------------------------------------------------------

bool bot_client_manager::check_command ( const text_bot_command& data )
{
    if ( !data.is_valid () )
    {
        if ( !m_commands->contains ( data ) )
        {
            WARNING ( data.name << "ignored - not registered command" << "<-- R" );
        }
        else
        {
            WARNING ( data.name << "ignored" << "<-- R" );
        }

        return false;
    }

    return true;
}

bool bot_client_manager::check_command ( const binary_bot_command& data )
{
    if ( !data.is_valid () )
    {
        if ( !m_commands->contains ( data ) )
        {
            WARNING ( data.name << "ignored - not registered command" << "<-- R" );
        }
        else
        {
            WARNING ( data.name << "ignored" << "<-- R" );
        }

        return false;
    }

    return true;
}

// --------------------------------------------------------------------------------------------------------------------

bool bot_client_manager::contains_hidden ( int id ) const
{
    auto it = find_hidden ( id );

    return it != m_hidden_commands.end ();
}

std::vector < int >::const_iterator bot_client_manager::find_hidden ( int id ) const
{
    return std::find_if ( m_hidden_commands.cbegin (), m_hidden_commands.cend (), [ id ] ( int c_id ) -> bool
    {
        return c_id == id;
    } );
}
