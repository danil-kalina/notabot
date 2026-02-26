
#ifndef APP_DEFINES_H
#define APP_DEFINES_H

#include <QObject>

class app_defines : public QObject
{
    Q_OBJECT

public:
    app_defines ( QObject* parent = nullptr );
    ~app_defines ();

    static void log_init ( const QObject* obj );
    static void log_destroy ( const QObject* obj );
};

#endif
