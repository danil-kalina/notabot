
#ifndef DATA_KATAGODOTS_CONFIG_H
#define DATA_KATAGODOTS_CONFIG_H

#include "data_bot_json_base.h"

#include <QMetaType>

struct data_katagodots_config : public data_bot_json_base
{
    int default_board_x_size = 0;
    int default_board_y_size = 0;

    void load_from ( const QByteArray& file_data );
    void replace_values ( QByteArray& file_data );

    virtual QString json_key () const override;
    virtual QJsonObject& json_value () override;
    virtual void set_json_value ( const QJsonObject& object ) override;

    void clear ();
};

Q_DECLARE_METATYPE ( data_katagodots_config )

#endif
