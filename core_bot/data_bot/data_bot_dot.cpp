
#include "data_bot_dot.h"

QString data_bot_dot::json_key () const
{
    return "bot_dot";
}

QJsonObject& data_bot_dot::json_value ()
{
    QJsonObject& object = data_bot_json_base::json_value ();

    object [ "player_id" ] = QString::number ( player_id );
    object [ "team_id" ] = QString::number ( team_id );

    object [ "i" ] = QString::number ( I );
    object [ "j" ] = QString::number ( J );

    return object;
}

void data_bot_dot::set_json_value  ( const QJsonObject& object )
{
    player_id = object [ "player_id" ].toString ( "0" ).toInt ();
    team_id = object [ "team_id" ].toString ( "0" ).toInt ();

    I = object [ "i" ].toString ( "0" ).toInt ();
    J = object [ "j" ].toString ( "0" ).toInt ();
}

void data_bot_dot::clear ()
{
    player_id = 0;
    team_id = 0;

    I = 0;
    J = 0;
}

bool operator == ( const data_bot_dot& d1, const data_bot_dot& d2 ) { return d1.I == d2.I && d1.J == d2.J && d1.team_id == d2.team_id; }
bool operator != ( const data_bot_dot& d1, const data_bot_dot& d2 ) { return !( d1 == d2 ); }
