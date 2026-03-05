
#include "app_settings.h"

#include "base/app_settings_storage.h"

#include "core.h"
#include "path_manager.h"
#include "app_settings_main.h"
#include "app_settings_connection.h"

#include <QSettings>
#include <QDebug>
#include <QFile>

#define DEBUG( debug ) qDebug ().noquote () << "settings ::" << debug
#define WARNING( debug ) qWarning ().noquote () << "settings ::" << debug

app_settings::app_settings ()
{
    m_storage = new app_settings_storage ();
    m_storage->set_file_path ( core::paths ()->settings_path );

    initialize ();

    if ( !QFile ( core::paths ()->settings_path ).exists () )
        save ();
}

app_settings::~app_settings ()
{
	delete m_storage;
}

void app_settings::initialize ()
{
    m_storage->register_page ( core::settings_main () );
    m_storage->register_page ( core::settings_connection () );

    m_storage->load_settings ();
}

void app_settings::save ()
{
    DEBUG ( "save --- all settings" );

    QList < app_settings_base* > pages ( m_storage->get_pages () );

    for ( int i = 0; i < pages.count (); i++ )
        save ( pages [ i ] );
}

void app_settings::save ( app_settings_base* page )
{
    save ( QList < app_settings_base* > () << page );
}

void app_settings::save ( QList< app_settings_base* > pages )
{
    {
        QSettings settings ( m_storage->get_file_path (), QSettings::IniFormat );

        foreach ( app_settings_base* page, pages )
        {
            bool is_in_settings = m_storage->get_pages ().contains ( page );

            if ( !is_in_settings )
            {
                WARNING ( "save --- page is not registered" << page->key () );
                return;
            }

            DEBUG ( "save ---" << page->key () );

            if ( is_in_settings )
                m_storage->save_settings ( page, settings );
        }
    }

    Q_EMIT on_saved ();
}
