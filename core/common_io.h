
#ifndef COMMON_IO_H
#define COMMON_IO_H

#include <QString>

namespace common_io
{
    void remove_slash_end ( QString& path );
    bool make_dir ( const QString& path );
    void save_file_data ( const QString& file_path, const QByteArray& file_data );
    QByteArray read_file_data ( const QString& file_path );
}

#endif
