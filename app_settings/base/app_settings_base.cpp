
#include "app_settings_base.h"

app_settings_base::app_settings_base ( const QString& key )
	: QObject ()
	, m_key ( key )
{
	Q_ASSERT ( !m_key.isEmpty () );
}

app_settings_base::~app_settings_base ()
{
    qDeleteAll ( m_params );

    m_params.clear ();
}

const QString& app_settings_base::key () const
{
	return m_key;
}

app_settings_base::params_list& app_settings_base::get_params ()
{
    return m_params;
}
