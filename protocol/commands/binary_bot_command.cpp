
#include "binary_bot_command.h"

#include "common_bot_hash.h"

#include <QDebug>
#include <QDataStream>
#include <QIODevice>

binary_bot_command::binary_bot_command ()
{
}

binary_bot_command::binary_bot_command ( const QString& name, qintptr descriptor )
    : name ( name ), descriptor ( descriptor )
{
}

binary_bot_command::binary_bot_command ( const QByteArray& array, qintptr descriptor )
    : descriptor ( descriptor )
{
    QDataStream stream ( array );
    stream.setVersion ( QDataStream::Qt_6_0 );

    stream >> name;
    stream >> data;
    stream >> hash;
}

bool binary_bot_command::is_valid () const
{
    return !name.isEmpty () && hash == crc32 ( data );
}

QByteArray binary_bot_command::message () const
{
	QByteArray data_to_send;

	QDataStream stream ( &data_to_send, QIODevice::WriteOnly );
    stream.setVersion ( QDataStream::Qt_6_0 );

    stream << name;
    stream << data;
    stream << crc32 ( data );

	return data_to_send;
}

quint32 binary_bot_command::crc32 ( const QByteArray& data ) const
{
    QByteArray byte_array = common_bot_hash::secret_sentence.toUtf8 () + data;

    return common_bot_hash::crc32 ( byte_array );
}
