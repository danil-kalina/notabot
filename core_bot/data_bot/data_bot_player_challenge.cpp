
#include "data_bot_player_challenge.h"

#include <QString>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>
#include <QJsonDocument>

QString data_bot_player_challenge::json_key () const
{
    return "bot_player_challenge";
}

QJsonObject& data_bot_player_challenge::json_value ()
{
    QJsonObject& object = data_bot_json_base::json_value ();

    object [ "player_id" ] = QString::number ( player_id );
    object [ "player_name" ] = player_name;

    object [ "elo" ] = QString::number ( elo );

    object [ "is_demo" ] = is_demo;

    return object;
}

void data_bot_player_challenge::set_json_value  ( const QJsonObject& object )
{
    player_id = object [ "player_id" ].toString ( "0" ).toUInt ();
    player_name = object [ "player_name" ].toString ( "" );

    elo = object [ "elo" ].toString ( "0" ).toInt ();

    is_demo = object [ "is_demo" ].toBool ( false );
}

void data_bot_player_challenge::clear ()
{
    player_id = 0;
    player_name.clear ();

    elo = 0;

    is_demo = false;
}

// ---------------------------------------------------------------------------------------------------------------------
