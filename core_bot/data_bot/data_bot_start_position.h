
#ifndef DATA_BOT_START_POSITION_H
#define DATA_BOT_START_POSITION_H

#include "data_bot_json_base.h"
#include "data_bot_dot.h"

#include <QMetaType>

struct data_bot_start_position : public data_bot_json_base
{
    std::vector < data_bot_dot > dots;

    virtual QString json_key () const override;
    virtual QJsonObject& json_value () override;
    virtual void set_json_value ( const QJsonObject& object ) override;

    void clear ();
};

Q_DECLARE_METATYPE ( data_bot_start_position )

#endif
