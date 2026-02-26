
#ifndef APP_SETTINGS_H
#define APP_SETTINGS_H

#include <QObject>
#include <QList>

class app_settings_base;
class app_settings_storage;

class app_settings : public QObject
{
    Q_OBJECT

public:
    app_settings ();
    ~app_settings ();

private:
    void initialize ();

public:
    app_settings_storage* storage () { return m_storage; }

    void save ();
    void save ( app_settings_base* page );
    void save ( QList < app_settings_base* > pages );

signals:
    void on_saved ();

protected:
    app_settings_storage* m_storage;

};

#endif
