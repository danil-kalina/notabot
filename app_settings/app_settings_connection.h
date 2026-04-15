
#ifndef APP_SETTINGS_CONNECTION_H
#define APP_SETTINGS_CONNECTION_H

#include "base/app_settings_base.h"

class app_settings_connection : public app_settings_base
{
    Q_OBJECT

public:
    QString	bot_host;
    QString	bot_port;
    QString	bot_secret_sentence;
    QString	bot_name;

    QString selected_model;

public:
    QString	bot_host_default;
    QString	bot_port_default;
    QString	bot_secret_sentence_default;
    QString	bot_name_default;

public:
    app_settings_connection () :
        app_settings_base ( "app_settings_connection" )
    {
        bot_host_default = "127.0.0.1";
        bot_port_default = "55555";
        bot_secret_sentence_default = "notago.ru";
        bot_name_default = "notago.ru";

        ADD_PARAM ( bot_host, bot_host_default );
        ADD_PARAM ( bot_port, bot_port_default );
        ADD_PARAM ( bot_secret_sentence, bot_secret_sentence_default );
        ADD_PARAM ( bot_name, bot_name_default );

        ADD_PARAM ( selected_model, "" );
    }
};

#endif
