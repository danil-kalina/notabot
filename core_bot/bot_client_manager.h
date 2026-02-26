
#ifndef BOT_CLIENT_MANAGER_H
#define BOT_CLIENT_MANAGER_H

#include <QSet>
#include <QAbstractSocket>
#include <QObject>

class text_bot_command;
class binary_bot_command;
class bot_client_commands_handler;
enum class bot_command;

class QWebSocket;

class bot_client_manager : public QObject
{
    Q_OBJECT

private:
    friend class bot_client_commands_handler;

public:
    explicit bot_client_manager ();
    virtual ~bot_client_manager ();

    bot_client_commands_handler* commands () { return m_commands.get (); }

    bool is_connected ();
    bool is_disconnected ();

public:
    void add_hidden_command ( bot_command command );
    void send_stored_commands ();

    void connect ( const QString& host, const QString& port );
    void disconnect ();
    void abort ();

    void send_data ( const text_bot_command& data );
    void send_data ( const binary_bot_command& data );

signals:
    void on_connecting ();
    void on_connected ();
    void on_disconnected ();
    void on_error ();

private:
    void init ();
    void destroy ();

    bool check_command ( const text_bot_command& data );
    bool check_command ( const binary_bot_command& data );

    bool contains_hidden ( int id ) const;
    std::vector < int >::const_iterator find_hidden ( int id ) const;

protected:
    bool is_socket_connected ();
    bool is_socket_disconnected ();

protected slots:
    void do_socket_connected ();
    void do_socket_disconnected ();
    void do_socket_error ( QAbstractSocket::SocketError error );
    void do_text_message ( QString message );
    void do_binary_message ( QByteArray message );

protected:
    std::unique_ptr < QWebSocket > m_socket;
    std::unique_ptr < bot_client_commands_handler > m_commands;

    std::vector < int > m_hidden_commands;

private:
    bool m_is_connected = false;
    bool m_is_disconnected = true;

};

#endif
