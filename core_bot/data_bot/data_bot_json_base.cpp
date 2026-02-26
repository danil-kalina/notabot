
#include "data_bot_json_base.h"

#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>

data_bot_json_base::~data_bot_json_base ()
{

}

QString data_bot_json_base::json ( QJsonDocument::JsonFormat format )
{
    return json ( json_value (), format );
}

QString data_bot_json_base::json ( const QJsonObject& value, QJsonDocument::JsonFormat format ) const
{
    return QJsonDocument ( value ).toJson ( format );
}

void data_bot_json_base::set_json ( const QString& value )
{
    QJsonDocument doc = QJsonDocument::fromJson ( value.toUtf8 () );

    set_json_value ( doc.object () );
}

QJsonObject& data_bot_json_base::json_value ()
{
    return json_object;
}
