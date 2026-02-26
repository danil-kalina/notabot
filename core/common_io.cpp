
#include "common_io.h"

#include <QDir>
#include <QFile>
#include <QDataStream>
#include <QProcess>
#include <QDesktopServices>
#include <QUrl>
#include <QDebug>

#define DEBUG( debug ) qDebug ().noquote () << "io ::" << debug
#define WARNING( debug ) qWarning ().noquote () << "io ::" << debug

namespace common_io
{

void remove_slash_end ( QString& path )
{
    QChar last_char = path.at ( path.size () - 1 );

    if ( last_char == '/' || last_char == '\\' )
        path = path.left ( path.size () - 1 );
}

bool make_dir ( const QString& path )
{
    if ( path.isEmpty () )
		return false;

    QString d = path;

    remove_slash_end ( d );

    if ( QDir ( path ).exists() )
		return true;

    DEBUG ( "make_dir" << d );

	return QDir ().mkpath ( d );
}

void save_file_data ( const QString& file_path, const QByteArray& file_data )
{
    QFile file ( file_path );

    if ( !file.open ( QIODevice::WriteOnly | QIODevice::Truncate ) )
    {
        qWarning () << "save_file_data - Could not open to write" << file_path;
        return;
    }

    file.write ( file_data );
    file.close ();
}

QByteArray read_file_data ( const QString& file_path )
{
    QByteArray file_data;

    QFile file ( file_path );

    if ( !file.open ( QIODevice::ReadOnly ) )
    {
        qWarning () << "read_file_data - Could not open" << file_path;
        return file_data;
    }

    file_data = file.readAll ();

    file.close ();

    return file_data;
}

}
