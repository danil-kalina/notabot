
#ifndef DATA_BOT_PLAYER_CHALLENGE_H
#define DATA_BOT_PLAYER_CHALLENGE_H

#include "data_bot_json_base.h"

#include <QMetaType>

struct data_bot_player_challenge : public data_bot_json_base
{
    quint32 player_id = 0;
    QString player_name;

    int elo = 0;

    bool is_demo = false;

    virtual QString json_key () const override;
    virtual QJsonObject& json_value () override;
    virtual void set_json_value ( const QJsonObject& object ) override;

    void clear ();
};

Q_DECLARE_METATYPE ( data_bot_player_challenge )

#endif
