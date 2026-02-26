
#ifndef DATA_BOT_JSON_BASE_H
#define DATA_BOT_JSON_BASE_H

#include <QString>
#include <QMetaType>
#include <QJsonObject>
#include <QJsonDocument>

struct data_bot_json_base
{
    virtual ~data_bot_json_base ();

    QJsonObject json_object;

    QString json ( QJsonDocument::JsonFormat format = QJsonDocument::Compact );
    QString json ( const QJsonObject& value, QJsonDocument::JsonFormat format = QJsonDocument::Compact ) const;
    void set_json ( const QString& value );

    virtual QString json_key () const = 0;
    virtual QJsonObject& json_value ();
    virtual void set_json_value ( const QJsonObject& object ) = 0;
};

#endif
