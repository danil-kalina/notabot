
#ifndef DATA_BOT_DOT_H
#define DATA_BOT_DOT_H

#include "data_bot_json_base.h"

#include <QMetaType>

struct data_bot_dot : public data_bot_json_base
{
    int player_id = 0;
    int team_id = 0;

    int I = 0;
    int J = 0;

    //    1  2  3  4  5  6  7  8  9  10 11 12 13 14 I
    // 14 .  .  .  .  .  .  .  .  .  .  .  .  .  .
    // 13 .  .  .  .  .  .  .  .  .  .  .  .  .  .
    // 12 .  .  .  .  .  .  .  .  .  .  .  .  .  .
    // 11 .  .  .  .  .  .  .  .  .  .  .  .  .  .
    // 10 .  .  .  .  .  .  .  .  .  .  .  .  .  .
    //  9 .  .  .  .  .  .  .  .  .  .  .  .  .  .
    //  8 .  .  .  .  .  .  X  O  .  .  .  .  .  .
    //  7 .  .  .  .  .  .  O  X  .  .  .  .  .  .
    //  6 .  .  .  .  .  .  .  .  .  .  .  .  .  .
    //  5 .  .  .  .  .  .  .  .  .  .  .  .  .  .
    //  4 .  .  .  .  .  .  .  .  .  .  .  .  .  .
    //  3 .  .  .  .  .  .  .  .  .  .  .  .  .  .
    //  2 .  .  .  .  .  .  .  .  .  .  .  .  .  .
    //  1 .  .  .  .  .  .  .  .  .  .  .  .  .  .
    //  J

    virtual QString json_key () const override;
    virtual QJsonObject& json_value () override;
    virtual void set_json_value ( const QJsonObject& object ) override;

    void clear ();
};

bool operator == ( const data_bot_dot& d1, const data_bot_dot& d2 );
bool operator != ( const data_bot_dot& d1, const data_bot_dot& d2 );

// --------------------------------------------------------------------------------------------------------------------

Q_DECLARE_METATYPE ( data_bot_dot )

#endif
