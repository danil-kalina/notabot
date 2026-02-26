
#include "debug_stream.h"

#include <QDebug>

debug_stream::debug_stream ()
{
	m_file = 0;
	m_std = 0;
}

debug_stream::~debug_stream ()
{
    qDebug () << "destroy :: debug_stream";

    delete m_file;
    delete m_std;

    delete m_log;
}

void debug_stream::initialize ( const QString& log_path )
{
	Q_ASSERT( !m_file && !m_std );

	if ( m_file || m_std )
		return;

    m_log = new QFile ( log_path );
    m_log->open ( QIODevice::WriteOnly | QIODevice::Unbuffered | QIODevice::Text );

    Q_ASSERT ( m_log->isWritable () );

    m_file = new QTextStream ( m_log );
    m_std = new QTextStream ( stdout );
}

void debug_stream::print ( const QString& message, const QString& debug )
{
    static QString last_command;

    QTextStream &std = *( m_std );
    QTextStream &file = *( m_file );

    QString command_name;

    if ( debug.isEmpty () )
	{
        command_name = message;
        command_name = command_name.left ( command_name.indexOf (' ') + 1 );
	}
	else
        command_name = debug;

    if ( last_command != command_name )
	{
        last_command = command_name;

		std  << '\n';
		file << '\n';

        Q_EMIT on_message ( "" );
	}

    if ( debug.isEmpty () )
	{
		std  << message << '\n';
		file << message << '\n';

        Q_EMIT on_message ( message );
	}
	else
	{
		std << debug << " " << message << '\n';
		file << debug << " " << message << '\n';

        Q_EMIT on_message ( debug + " " + message );
	}

    std.flush ();
    file.flush ();
}
