
#include "data_bot_battle_rules.h"

#include <QString>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>
#include <QJsonDocument>

QString data_bot_battle_rules::json_key () const
{
    return "bot_battle_rules";
}

QJsonObject& data_bot_battle_rules::json_value ()
{
    QJsonObject& object = data_bot_json_base::json_value ();

    object [ "use_fixed_size" ] = use_fixed_size;
    object [ "size_width" ] = QString::number ( size_width );
    object [ "size_height" ] = QString::number ( size_height );

    object [ "position" ] = enum_to_string ( position );

    object [ "use_capture_empty" ] = use_capture_empty;
    object [ "use_no_draw" ] = use_no_draw;
    object [ "use_grounding" ] = use_grounding;
    object [ "use_free_captured_dots" ] = use_free_captured_dots;

    object [ "battle_time_secs" ] = QString::number ( battle_time_secs );
    object [ "player_time_secs" ] = QString::number ( player_time_secs );
    object [ "turn_time_secs" ] = QString::number ( turn_time_secs );
    object [ "dots_to_capture" ]  = QString::number ( dots_to_capture );

    return object;
}

void data_bot_battle_rules::set_json_value  ( const QJsonObject& object )
{
    use_fixed_size = object [ "use_fixed_size" ].toBool ( false );

    size_width = object [ "size_width" ].toString ( "0" ).toInt ();
    size_height = object [ "size_height" ].toString ( "0" ).toInt ();

    position = bot_battle_rules_start_position_to_enum ( object [ "position" ].toString ( enum_to_string ( data_bot_battle_rules::start_position::free ) ) );

    use_capture_empty = object [ "use_capture_empty" ].toBool ( false );
    use_no_draw = object [ "use_no_draw" ].toBool ( false );
    use_grounding = object [ "use_grounding" ].toBool ( false );
    use_free_captured_dots = object [ "use_free_captured_dots" ].toBool ( false );

    battle_time_secs = object [ "battle_time_secs" ].toString ( "0" ).toInt ();
    player_time_secs = object [ "player_time_secs" ].toString ( "0" ).toInt ();
    turn_time_secs = object [ "turn_time_secs" ].toString ( "0" ).toInt ();
    dots_to_capture = object [ "dots_to_capture" ].toString ( "0" ).toInt ();
}

void data_bot_battle_rules::clear ()
{
    use_fixed_size = false;
    size_width = 0;
    size_height = 0;

    position = data_bot_battle_rules::start_position::free;

    use_capture_empty = true;
    use_no_draw = false;
    use_grounding = false;
    use_free_captured_dots = false;

    battle_time_secs = 0;
    player_time_secs = 0;
    turn_time_secs = 0;
    dots_to_capture = 0;
}

// ---------------------------------------------------------------------------------------------------------------------

bool operator == ( const data_bot_battle_rules& sb1, const data_bot_battle_rules& sb2 )
{
    if ( sb1.use_fixed_size != sb2.use_fixed_size )
        return false;
    if ( sb1.size_width != sb2.size_width )
        return false;
    if ( sb1.size_height != sb2.size_height )
        return false;

    if ( sb1.position != sb2.position )
        return false;

    if ( sb1.use_capture_empty != sb2.use_capture_empty )
        return false;
    if ( sb1.use_no_draw != sb2.use_no_draw )
        return false;
    if ( sb1.use_grounding != sb2.use_grounding )
        return false;
    if ( sb1.use_free_captured_dots != sb2.use_free_captured_dots )
        return false;

    return true;
}

bool operator != ( const data_bot_battle_rules& sb1, const data_bot_battle_rules& sb2 ) { return !( sb1 == sb2 ); }

// ---------------------------------------------------------------------------------------------------------------------

QString enum_to_string ( data_bot_battle_rules::start_position position )
{
    switch ( position )
    {

    case data_bot_battle_rules::start_position::free:         return "free";
    case data_bot_battle_rules::start_position::cross:        return "cross";
    case data_bot_battle_rules::start_position::cross_2x:     return "cross_2x";
    case data_bot_battle_rules::start_position::cross_4x4_r:  return "cross_4x4_r";
    case data_bot_battle_rules::start_position::cross_4x4_f:  return "cross_4x4_f";

    case data_bot_battle_rules::start_position::COUNT:        return "count";

    default: return "";

    }
}

data_bot_battle_rules::start_position bot_battle_rules_start_position_to_enum ( const QString& position )
{
    if ( enum_to_string ( data_bot_battle_rules::start_position::free ) == position )
        return data_bot_battle_rules::start_position::free;

    if ( enum_to_string ( data_bot_battle_rules::start_position::cross ) == position )
        return data_bot_battle_rules::start_position::cross;

    if ( enum_to_string ( data_bot_battle_rules::start_position::cross_2x ) == position )
        return data_bot_battle_rules::start_position::cross_2x;

    if ( enum_to_string ( data_bot_battle_rules::start_position::cross_4x4_r ) == position )
        return data_bot_battle_rules::start_position::cross_4x4_r;

    if ( enum_to_string ( data_bot_battle_rules::start_position::cross_4x4_f ) == position )
        return data_bot_battle_rules::start_position::cross_4x4_f;

    return data_bot_battle_rules::start_position::COUNT;
}
