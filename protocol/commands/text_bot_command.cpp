
#include "text_bot_command.h"

#include "common_bot_hash.h"

text_bot_command::text_bot_command ()
    : descriptor ( -1 )
{
}

text_bot_command::text_bot_command ( const QString& message, qintptr descriptor )
    : descriptor ( descriptor )
{
    int length = message.length ();

    // minimum message size = 10 "[name] [hash]"
    if ( length < 10 )
        return;

    hash = message.last ( 8 );

    // message = "0 FFFFFFFF"
    // name = 0
    // hash = FFFFFFFF
    int index_left = message.indexOf ( ' ' );
    if ( index_left > 0 )
    {
        name = message.first ( index_left );

        int body_length = ( length - 8 - 1 ) - ( index_left + 1 );

        if ( body_length > 0 )
            body = message.sliced ( index_left + 1, body_length );
    }
}

bool text_bot_command::is_valid () const
{
    QString h = crc32 ( name + body );
    return !name.isEmpty () && hash == h;
}

QString text_bot_command::message () const
{
    if ( body.isEmpty () )
        return QString ( "%1 %2" ).arg ( name, crc32 ( name + body ) );
    else
        return QString ( "%1 %2 %3" ).arg ( name, body, crc32 ( name + body ) );
}

QString	text_bot_command::crc32 ( const QString& data ) const
{
    return QString ( "%1" ).arg ( common_bot_hash::crc32 ( ( QString ( "%1%2" ).arg ( common_bot_hash::secret_sentence, data ) ).toUtf8 () ), 8, 16, QLatin1Char ( '0' ) );
}
