
#ifndef LOGGER_H
#define LOGGER_H

#define START_LOGGER( LOGFILE ) \
    core::debug ()->initialize ( LOGFILE ); \
    qInstallMessageHandler ( debug_message_handler ); \
    qDebug ( "start logging!" );

#include "core.h"
#include "debug_stream.h"

#include <stdlib.h>

#include <QMutex>
#include <QDateTime>

QString DEBUG_LAST_TIME_STRING;

void debug_message_handler ( QtMsgType type, const QMessageLogContext& /*context*/, const QString& msg )
{
    static QMutex locker;

    locker.lock ();

	QString message = msg;

	message.replace ( "\\\\", "\\" );

	QDateTime date_time = QDateTime::currentDateTimeUtc ().toLocalTime ();

	QString date_time_string = date_time.toString ( "dd.MM.yyyy - HH:mm" );

	if ( DEBUG_LAST_TIME_STRING != date_time_string )
	{
		DEBUG_LAST_TIME_STRING = date_time_string;

		QString text = QString ( "[ TIME ] - [ %1 ]" ).arg ( date_time.toString ( "dd.MM.yyyy - HH:mm:ss" ) );

        core::debug ()->print ( text );
	}

	switch ( static_cast < int > ( type ) )
	{

	case QtDebugMsg:
	{
        core::debug ()->print ( message );
		break;
	}

	case QtWarningMsg:
	{
        core::debug ()->print ( "!!! WARNING !!! " + message );
		break;
	}

	case QtCriticalMsg:
	{
        core::debug ()->print ( "!!! CRITICAL !!! " + message );
		break;
	}

	case QtFatalMsg:
	{
        core::debug ()->print ( "!!! FATAL_ERROR !!! " + message );

        locker.unlock ();

		exit ( EXIT_FAILURE );
	}

	}

    locker.unlock ();
}

#endif
