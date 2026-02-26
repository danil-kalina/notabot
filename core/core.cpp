
#include "core.h"

#include "path_manager.h"
#include "debug_stream.h"
#include "logger.h"
#include "version.h"

#include "app_settings.h"
#include "app_settings_main.h"
#include "app_settings_connection.h"

#include <QDir>
#include <QCoreApplication>

#define DEBUG( debug ) qDebug ().noquote () << "core ::" << debug
#define WARNING( debug ) qWarning () << "core ::" << debug

namespace core
{

void initialize ()
{
    set_attributes ();

    g_path_manager = new path_manager ();
    g_debug_stream = new debug_stream ();

    start_logger ();

    g_app_settings_main = new app_settings_main ();
    g_app_settings_connection = new app_settings_connection ();
    g_app_settings = new app_settings ();
}

void destroy ()
{
    settings ()->save ();

    delete g_app_settings;
    delete g_app_settings_connection;
    delete g_app_settings_main;

    delete g_path_manager;
    delete g_debug_stream;
}

void set_attributes ()
{
    QDir::setCurrent ( qApp->applicationDirPath () );
}

void start_logger ()
{
    START_LOGGER ( paths ()->logs_path );

    DEBUG ( QDateTime::currentDateTime ().toString ( "dd.MM.yyyy - HH:mm:ss" ) );
    DEBUG ( "" );
    DEBUG ( "version:" << APP_PRODUCT_NAME << "::" << VER_APP_FILEVERSION_STR );
    DEBUG ( "system:" << QSysInfo::prettyProductName () );
    DEBUG ( "" );
    DEBUG ( "current path:" << QDir::toNativeSeparators ( QDir::currentPath () ) );

    paths ()->debug ();
}

path_manager* paths () { return g_path_manager; }
debug_stream* debug () { return g_debug_stream; }

app_settings* settings () { return g_app_settings; }
app_settings_main* settings_main () { return g_app_settings_main; }
app_settings_connection* settings_connection () { return g_app_settings_connection; }

path_manager* g_path_manager = nullptr;
debug_stream* g_debug_stream = nullptr;

app_settings* g_app_settings = nullptr;
app_settings_main* g_app_settings_main = nullptr;
app_settings_connection* g_app_settings_connection = nullptr;

}
