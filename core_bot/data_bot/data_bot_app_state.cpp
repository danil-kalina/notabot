
#include "data_bot_app_state.h"

#include <QString>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>
#include <QJsonDocument>

QString data_bot_app_state::json_key () const
{
    return "bot_app_state";
}

QJsonObject& data_bot_app_state::json_value ()
{
    QJsonObject& object = data_bot_json_base::json_value ();

    object [ "app_name" ] = app_name;
    object [ "app_version" ] = app_version;

    object [ "player_id" ] = QString::number ( player_id );
    object [ "player_name" ] = player_name;

    object [ "current_page_name" ] = current_page_name;
    object [ "notification_battle_challenges" ] = notification_battle_challenges;
    object [ "notification_take_demo_challenges" ] = notification_take_demo_challenges;

    object [ "katagodots_show_game_board" ] = katagodots_show_game_board;

    object [ "allow_rules_change_size" ] = allow_rules_change_size;
    object [ "allow_rules_change_start_position" ] = allow_rules_change_start_position;
    object [ "allow_rules_change_time" ] = allow_rules_change_time;
    object [ "allow_rules_change_dots_capture" ] = allow_rules_change_dots_capture;

    object [ "battle_id" ] = QString::number ( battle_id );
    object [ "is_game_in_progress" ] = is_game_in_progress;

    return object;
}

void data_bot_app_state::set_json_value  ( const QJsonObject& object )
{
    app_name = object [ "app_name" ].toString ( "" );
    app_version = object [ "app_version" ].toString ( "" );

    player_id = object [ "player_id" ].toString ( "0" ).toUInt ();
    player_name = object [ "player_name" ].toString ( "" );

    current_page_name = object [ "current_page_name" ].toString ( "" );
    notification_battle_challenges = object [ "notification_battle_challenges" ].toBool ( false );
    notification_take_demo_challenges = object [ "notification_take_demo_challenges" ].toBool ( false );

    katagodots_show_game_board = object [ "katagodots_show_game_board" ].toBool ( false );

    allow_rules_change_size = object [ "allow_rules_change_size" ].toBool ( false );
    allow_rules_change_start_position = object [ "allow_rules_change_start_position" ].toBool ( false );
    allow_rules_change_time = object [ "allow_rules_change_time" ].toBool ( false );
    allow_rules_change_dots_capture = object [ "allow_rules_change_dots_capture" ].toBool ( false );

    battle_id = object [ "battle_id" ].toString ( "0" ).toLongLong ();
    is_game_in_progress = object [ "is_game_in_progress" ].toBool ( false );
}

void data_bot_app_state::clear ()
{
    app_name.clear ();
    app_version.clear ();

    player_id = 0;
    player_name.clear ();

    current_page_name.clear ();
    notification_battle_challenges = false;
    notification_take_demo_challenges = false;

    katagodots_show_game_board = false;

    allow_rules_change_size = false;
    allow_rules_change_start_position = false;
    allow_rules_change_time = false;
    allow_rules_change_dots_capture = false;

    battle_id = 0;
    is_game_in_progress = false;
}
