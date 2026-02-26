
#ifndef BINARY_BOT_COMMAND_H
#define BINARY_BOT_COMMAND_H

#include <QString>
#include <QMetaType>

class binary_bot_command
{
public:
    binary_bot_command ();
    binary_bot_command ( const QString& name, qintptr descriptor = -1 );
    binary_bot_command ( const QByteArray& array, qintptr descriptor = -1 );

    bool is_valid () const;

    QByteArray message () const;

private:
    quint32 crc32 ( const QByteArray& data ) const;

public:
    QString name;
    QByteArray data;
    quint32 hash;

    QString data_string;

    qintptr descriptor;

};

Q_DECLARE_METATYPE ( binary_bot_command )

#endif
