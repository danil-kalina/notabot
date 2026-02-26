
#ifndef APP_SETTINGS_MAIN_H
#define APP_SETTINGS_MAIN_H

#include <QPoint>
#include <QSize>

#include "base/app_settings_base.h"

class app_settings_main : public app_settings_base
{
    Q_OBJECT

public:
    QPoint window_pos;
    QSize window_size;

public:
    app_settings_main () :
        app_settings_base ( "app_settings_main" )
    {
        ADD_PARAM ( window_pos, QPoint ( 0, 0 ) );
        ADD_PARAM ( window_size, QSize ( 1024, 768 ) );
    }
};

#endif
