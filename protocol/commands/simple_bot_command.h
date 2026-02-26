
#ifndef SIMPLE_BOT_COMMAD_H
#define SIMPLE_BOT_COMMAD_H

class text_bot_command;
class binary_bot_command;

#include <QObject>

class simple_bot_command : public QObject
{
    Q_OBJECT

public:
    simple_bot_command ();

    virtual ~simple_bot_command ();

    virtual int id () const;
    virtual QString name () const;

    QString info () const;

    void use_text_protocol ();
    void use_bin_protocol ();

    void send ( qintptr descriptor = -1 );
    void send ( bool is_text_protocol, qintptr descriptor = -1 );
    void send_text ( qintptr descriptor = -1 );
    void send_bin ( qintptr descriptor = -1 );

    virtual void receive ( const binary_bot_command& command );
    virtual void receive ( const text_bot_command& command );

    virtual void parse ( binary_bot_command& command );

protected:
    void setup_stream ( QDataStream& stream );

signals:
    void on_send_text ( const text_bot_command& packet );
    void on_send_bin ( const binary_bot_command& packet );

    void on_from_server ();
    void on_from_client ( qintptr descriptor );

    void on_request_from_server ();
    void on_request_from_client ( qintptr descriptor );

    void on_string_from_client ( qintptr descriptor, const QString& value );
    void on_string_from_server ( const QString& value );

    void on_array_from_client ( qintptr descriptor, const QByteArray& value );
    void on_array_from_server ( const QByteArray& value );

protected:
    QScopedPointer < text_bot_command > m_command_text;
    QScopedPointer < binary_bot_command > m_command_binary;

    bool m_use_text_protocol = true;

};

#endif
