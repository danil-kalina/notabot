
#ifndef APP_SETTINGS_BASE_H
#define APP_SETTINGS_BASE_H

#include <QList>
#include <QVariant>

#include "app_settings_param.h"

#define ADD_PARAM(param, default_value)\
    param = default_value;\
    add_param (tr (#param), &param);

class app_settings_base : public QObject
{
	Q_OBJECT

public:
    typedef QList< app_settings_param_base* > params_list;

public:
    explicit app_settings_base ( const QString& key );
    virtual ~app_settings_base ();

    // page key, used in ini file, to get value (must use only english letters without space item)
    const QString& key () const;

    params_list& get_params ();

protected:
	// used in ini files as section name, must be initialized in derived class constructor
    const QString m_key;

	template < typename T >
    void add_param ( const QString& key, T* value )
	{
        app_settings_param_base* new_param = new app_settings_param < T > ( key, value );
        m_params.append ( new_param );
	}

private:
    params_list m_params;

};

#endif
