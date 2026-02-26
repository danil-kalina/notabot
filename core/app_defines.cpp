
#include "app_defines.h"

#include <QDebug>

app_defines::app_defines ( QObject* parent )
	: QObject ( parent )
{
}

app_defines::~app_defines ()
{

}

void app_defines::log_init ( const QObject* obj )
{
    qDebug ().noquote () << QString ( "initialize :: %1" ).arg ( obj->metaObject ()->className () );
}

void app_defines::log_destroy ( const QObject* obj )
{
    qDebug ().noquote () << QString ( "destroy :: %1" ).arg ( obj->metaObject ()->className () );
}
