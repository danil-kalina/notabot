
#include "app_settings_storage.h"

#include "app_settings_base.h"

#include <QSettings>

app_settings_storage::app_settings_storage ()
{

}

app_settings_storage::~app_settings_storage ()
{
    m_pages.clear ();
    m_ids.clear ();
}

void app_settings_storage::set_file_path ( const QString& filePath )
{
    m_file_path = filePath;
}

QString	app_settings_storage::get_file_path ()
{
    return m_file_path;
}

// --------------------------------------------------------------------------------------------------------------------

bool app_settings_storage::register_page ( app_settings_base* page )
{
    if ( m_ids.contains ( page->key () ) )
		return false;

    m_pages.append ( page );
    m_ids.insert ( page->key () );

	return true;
}

// --------------------------------------------------------------------------------------------------------------------

void app_settings_storage::load_settings ()
{
    for ( int i = 0; i < m_pages.count(); ++i )
	{
        app_settings_base* page = m_pages[ i ];

        QSettings settings ( m_file_path, QSettings::IniFormat );

        settings.beginGroup ( page->key () );
		{
            app_settings_base::params_list& params = page->get_params ();
            app_settings_base::params_list::Iterator item ( params.begin () );

            while ( item != params.end () )
			{
                app_settings_param_base* param = *item;

                QVariant value = settings.value ( param->key (), param->value () );

                Q_ASSERT ( value.isValid () );

                param->set_value ( value );

				++item;
			}
		}
		settings.endGroup();
	}
}

void app_settings_storage::save_settings ( app_settings_base* page, QSettings& settings )
{
    app_settings_base::params_list& params = page->get_params ();

    settings.beginGroup ( page->key () );
    {
        for ( int j = 0; j < params.count (); ++j )
        {
            const QString& param_name = params [ j ]->key ();
            const QVariant& check_value = params [ j ]->value ();

            Q_ASSERT ( check_value.isValid () );

            settings.setValue ( param_name, check_value );
        }
    }
    settings.endGroup ();
}

// --------------------------------------------------------------------------------------------------------------------

QList< app_settings_base* > app_settings_storage::get_pages ()
{
    return m_pages;
}
