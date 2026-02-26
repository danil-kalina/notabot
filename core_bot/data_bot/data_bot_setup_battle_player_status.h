
#ifndef DATA_BOT_SETUP_BATTLE_PLAYER_STATUS_H
#define DATA_BOT_SETUP_BATTLE_PLAYER_STATUS_H

#include "data_bot_json_base.h"

#include <QMetaType>

struct data_bot_setup_battle_player_status : public data_bot_json_base
{
    quint32 player_id = 0;
    QString player_name;

    quint8  team_id = 0; // 1 or 2

    bool is_ready = false;
    bool is_in_setup_battle = false;
    bool is_in_battle_rules = false;

    virtual QString json_key () const override;
    virtual QJsonObject& json_value () override;
    virtual void set_json_value ( const QJsonObject& object ) override;

    void clear ();
};

Q_DECLARE_METATYPE ( data_bot_setup_battle_player_status )

#endif
