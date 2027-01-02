
#include "path_manager.h"

#include "app_defines.h"

#include "common_io.h"
#include "version.h"

#include <QCoreApplication>
#include <QDebug>
#include <QDir>
#include <QFileInfo>
#include <QDateTime>
#include <QStandardPaths>

#define DEBUG( debug ) qDebug ().noquote () << "path ::" << debug
#define WARNING( debug ) qWarnin ().noquote () << "path ::" << debug

path_manager::path_manager ()
	: QObject ()
{
    app_defines::log_init ( this );

    initialize ();
}

path_manager::~path_manager ()
{
    app_defines::log_destroy ( this );
}

void path_manager::initialize ()
{
    app_dir = QDir::toNativeSeparators ( qApp->applicationDirPath () );
    app_data = app_dir;

#if ( defined ( Q_OS_WIN ) && !defined ( USE_PORTABLE ) )
    app_data = QDir::toNativeSeparators ( QStandardPaths::standardLocations ( QStandardPaths::AppDataLocation ).constFirst () );
#endif

#if ( defined ( Q_OS_WIN ) && defined ( USE_PORTABLE ) )
    app_data = QDir::toNativeSeparators ( app_data + QString ( "/db" ) );
#endif

    cache = QDir::toNativeSeparators ( app_data + QString ( "/cache" ) );

    logs_file = QString ( "%1_%2.log" ).arg ( QDateTime::currentDateTime ().toString ( "yyyy.MM.dd_HH.mm" ), VER_APP_ORIGINALFILENAME_STR );
    logs_dir = QDir::toNativeSeparators ( app_data + QString ( "/logs" ) );
    logs_path = logs_dir + QDir::separator () + logs_file;

    models_dir = QDir::toNativeSeparators ( app_data + QString ( "/models" ) );

    settings_path = QDir::toNativeSeparators ( app_data + QString ( "/%1_settings.ini" ).arg ( VER_APP_ORIGINALFILENAME_STR ) );

    common_io::make_dir ( app_data );
    common_io::make_dir ( cache );
    common_io::make_dir ( logs_dir );
    common_io::make_dir ( models_dir );
}

void path_manager::debug ()
{
#if ( defined ( Q_OS_WIN ) && defined ( USE_PORTABLE ) )
    DEBUG ( "portable # save data next to application" );
#endif
    DEBUG ( "app      " << app_dir );
    DEBUG ( "data     " << app_data );
    DEBUG ( "cache    " << cache );
    DEBUG ( "logs     " << logs_path );
    DEBUG ( "models   " << models_dir );
    DEBUG ( "settings " << settings_path );
}

