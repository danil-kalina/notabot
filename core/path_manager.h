
#ifndef PATH_MANAGER_H
#define PATH_MANAGER_H

#include <QObject>

class path_manager : public QObject
{
    Q_OBJECT

public:
    path_manager ();
    ~path_manager ();

private:
    void initialize ();

public:
    void debug ();

public:
    QString app_dir;
    QString app_data;

    QString cache;

    QString logs_file;
    QString logs_dir;
    QString logs_path;

    QString models_dir;

    QString settings_path;

};

#endif
