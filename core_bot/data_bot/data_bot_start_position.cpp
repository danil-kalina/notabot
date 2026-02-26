
#include "data_bot_start_position.h"

#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>
#include <QJsonDocument>

QString data_bot_start_position::json_key () const
{
    return "bot_start_position";
}

QJsonObject& data_bot_start_position::json_value ()
{
    QJsonObject& object = data_bot_json_base::json_value ();

    QJsonArray dots_array;
    {
        for ( data_bot_dot &dot : dots )
            dots_array.append ( dot.json_value () );
    }

    object [ "dots" ] = dots_array;

    return object;
}

void data_bot_start_position::set_json_value  ( const QJsonObject& object )
{
    clear ();

    if ( object.contains ( "dots" ) )
    {
        const QJsonArray array = object [ "dots" ].toArray ();

        for ( const QJsonValue& value : array )
        {
            data_bot_dot dot;
            dot.set_json_value ( value.toObject () );

            dots.push_back ( dot );
        }
    }
}

void data_bot_start_position::clear ()
{
    dots.clear ();
}
