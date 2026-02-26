
#ifndef TEXT_BOT_COMMAND_H
#define TEXT_BOT_COMMAND_H

#include <QString>
#include <QStringList>
#include <QMetaType>

class text_bot_command
{
public:
    text_bot_command ();
    text_bot_command ( const QString& message, qintptr descriptor = -1 );

    bool is_valid () const;

    QString message () const;

private:
    QString	crc32 ( const QString& data ) const;

public:
    QString name;
    QString body;
    QString hash;

    qintptr descriptor;

};

Q_DECLARE_METATYPE ( text_bot_command )

#endif
