
#ifndef COMMON_BOT_HASH_H
#define COMMON_BOT_HASH_H

#include <QString>

namespace common_bot_hash
{
    quint32 crc32 ( const QByteArray& byte_array );
    quint32 crc32 ( const char* buf, int size );

    extern quint32 crc32_table [];

    extern QString secret_sentence;
}

#endif
