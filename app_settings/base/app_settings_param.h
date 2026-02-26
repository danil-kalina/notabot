
#ifndef APP_SETTINGS_PARAM_H
#define APP_SETTINGS_PARAM_H

#include <QVariant>

class app_settings_param_base
{
public:
    virtual ~app_settings_param_base () {}

    virtual const QString & key () = 0;

    virtual void set_value ( const QVariant& value ) = 0;
    virtual QVariant value () = 0;
};

template <typename T>
class app_settings_param : public app_settings_param_base
{
public:
    explicit app_settings_param ( const QString& key, T* value )
        : m_key ( key ),
        m_value ( value )
    {
    }

    const QString& key () override
    {
        return m_key;
    }

    void set_value ( const QVariant& value ) override
    {
        *m_value = value.value< T >();
    }

    QVariant value () override
    {
        return QVariant::fromValue ( *m_value );
    }

private:
    const QString m_key;
    T* m_value;

};

#endif
