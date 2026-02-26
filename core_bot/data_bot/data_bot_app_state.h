
#ifndef DATA_BOT_APP_STATE_H
#define DATA_BOT_APP_STATE_H

#include "data_bot_json_base.h"

#include <QString>
#include <QObject>

struct data_bot_app_state : public data_bot_json_base
{
    data_bot_app_state () { }

    QString app_name;
    QString app_version;

    quint32 player_id = 0;
    QString player_name;

    QString current_page_name;
    bool notification_battle_challenges = false;
    bool notification_take_demo_challenges = false;

    bool katagodots_show_game_board = false;

    bool allow_rules_change_size = false;
    bool allow_rules_change_start_position = false;
    bool allow_rules_change_time = false;
    bool allow_rules_change_dots_capture = false;

    qint64 battle_id = 0;
    bool is_game_in_progress = false;

    bool is_valid_battle () const { return battle_id > 0; }

    virtual QString json_key () const override;
    virtual QJsonObject& json_value () override;
    virtual void set_json_value ( const QJsonObject& object ) override;

    void clear ();

};

Q_DECLARE_METATYPE ( data_bot_app_state )

#endif
