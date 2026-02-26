
#ifndef DATA_BOT_BATTLE_RULES_H
#define DATA_BOT_BATTLE_RULES_H

#include "data_bot_json_base.h"

#include <QMetaType>

struct data_bot_battle_rules : public data_bot_json_base
{
    enum class start_position
    {
        free = 0,
        cross,
        cross_2x,
        cross_4x4_r,
        cross_4x4_f,

        COUNT
    };

    bool use_fixed_size = false;

    int size_width = 0;
    int size_height = 0;

    start_position position = start_position::free;

    bool use_capture_empty = true;
    bool use_no_draw = false;
    bool use_grounding = false;
    bool use_free_captured_dots = false;

    int battle_time_secs = 0;
    int player_time_secs = 0;
    int turn_time_secs = 0;
    int dots_to_capture = 0;

    virtual QString json_key () const override;
    virtual QJsonObject& json_value () override;
    virtual void set_json_value ( const QJsonObject& object ) override;

    void clear ();
};

bool operator == ( const data_bot_battle_rules& sb1, const data_bot_battle_rules& sb2 );
bool operator != ( const data_bot_battle_rules& sb1, const data_bot_battle_rules& sb2 );

QString enum_to_string ( data_bot_battle_rules::start_position position );
data_bot_battle_rules::start_position bot_battle_rules_start_position_to_enum ( const QString& position );

Q_DECLARE_METATYPE ( data_bot_battle_rules )

#endif
