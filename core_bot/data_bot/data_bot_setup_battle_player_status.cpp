
#include "data_bot_setup_battle_player_status.h"

#include <QString>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>
#include <QJsonDocument>

QString data_bot_setup_battle_player_status::json_key () const
{
    return "bot_setup_battle_player_status";
}

QJsonObject& data_bot_setup_battle_player_status::json_value ()
{
    QJsonObject& object = data_bot_json_base::json_value ();

    object [ "player_id" ] = QString::number ( player_id );
    object [ "player_name" ] = player_name;

    object [ "team_id" ] = QString::number ( team_id );

    object [ "is_ready" ] = is_ready;
    object [ "is_in_setup_battle" ] = is_in_setup_battle;
    object [ "is_in_battle_rules" ] = is_in_battle_rules;

    return object;
}

void data_bot_setup_battle_player_status::set_json_value  ( const QJsonObject& object )
{
    player_id = object [ "player_id" ].toString ( "0" ).toUInt ();
    player_name = object [ "player_name" ].toString ( "" );

    team_id = static_cast < quint8 > ( object [ "team_id" ].toString ( "0" ).toUInt () );

    is_ready = object [ "is_ready" ].toBool ( false );
    is_in_setup_battle = object [ "is_in_setup_battle" ].toBool ( false );
    is_in_battle_rules = object [ "is_in_battle_rules" ].toBool ( false );
}

void data_bot_setup_battle_player_status::clear ()
{
    player_id = 0;
    player_name.clear ();

    team_id = 0;

    is_ready = false;
    is_in_setup_battle = false;
    is_in_battle_rules = false;
}

// ---------------------------------------------------------------------------------------------------------------------
