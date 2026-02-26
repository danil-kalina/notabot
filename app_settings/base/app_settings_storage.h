
#ifndef APP_SETTINGS_STORAGE_H
#define APP_SETTINGS_STORAGE_H

#include <QSet>
#include <qsettings.h>

class app_settings_base;

class app_settings_storage
{
public:
    app_settings_storage ();
    ~app_settings_storage ();

private:
    void initialize ();

public:
    void set_file_path ( const QString& filePath );
    QString	get_file_path ();

    bool register_page ( app_settings_base* page );

    void load_settings ();
    void save_settings ( app_settings_base* page, QSettings& settings );

    QList < app_settings_base* > get_pages ();

private:
    QList< app_settings_base* > m_pages;
    QSet< QString > m_ids;

    QString m_file_path;

};

#endif
