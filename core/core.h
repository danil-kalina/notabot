
#ifndef CORE_H
#define CORE_H

#include <qglobal.h>

class path_manager;
class debug_stream;

class app_settings;
class app_settings_main;
class app_settings_connection;

namespace core
{
    void initialize ();
    void destroy ();

    void set_attributes ();
    void start_logger ();

    path_manager* paths ();
    debug_stream* debug ();

    app_settings* settings ();
    app_settings_main* settings_main ();
    app_settings_connection* settings_connection ();

    extern path_manager* g_path_manager;
    extern debug_stream* g_debug_stream;

    extern app_settings* g_app_settings;
    extern app_settings_main* g_app_settings_main;
    extern app_settings_connection* g_app_settings_connection;
};

#endif
