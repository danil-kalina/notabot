
#include "data_katagodots_config.h"

#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>
#include <QJsonDocument>
#include <QStringList>

QString data_katagodots_config::json_key () const
{
    return "katagodots_config";
}

void data_katagodots_config::load_from ( const QByteArray& file_data )
{
    QString data = QString::fromLocal8Bit ( file_data.trimmed () );

    data.replace ( "\r", "" );
    data.replace ( " ", "" );

    QStringList list = data.split ( "\n" );

    foreach ( const QString& str, list )
    {
        QStringList key_value = str.split ( '=' );

        if ( key_value.count () == 2 )
        {
            if ( key_value.first () == "defaultBoardXSize" )
                default_board_x_size = key_value.last ().toInt ();

            if ( key_value.first () == "defaultBoardYSize" )
                default_board_y_size = key_value.last ().toInt ();
        }
    }
}

void data_katagodots_config::replace_values ( QByteArray& file_data )
{
    QString data = QString::fromUtf8 ( file_data );

    auto get_key_value = [ &data ] ( const QString& key )
    {
        QString str;

        int index1 = data.indexOf ( key );
        int index2 = data.indexOf ( "\n", index1 );

        if ( index2 > index1 )
        {
            str = data.mid ( index1, ( index2 - index1 ) + 1 );

            str.replace ( "\r", "" );
            str.replace ( "\n", "" );
        }

        return str;
    };

    QString key_value;

    key_value = get_key_value ( "defaultBoardXSize" );

    if ( !key_value.isEmpty () )
        data.replace ( key_value, QString ( "defaultBoardXSize = %1" ).arg ( default_board_x_size ) );

    key_value = get_key_value ( "defaultBoardYSize" );

    if ( !key_value.isEmpty () )
        data.replace ( key_value, QString ( "defaultBoardYSize = %1" ).arg ( default_board_y_size ) );

    file_data = data.toUtf8 ();
}

QJsonObject& data_katagodots_config::json_value ()
{
    QJsonObject& object = data_bot_json_base::json_value ();

    object [ "default_board_x_size" ] = default_board_x_size;
    object [ "default_board_y_size" ] = default_board_y_size;

    return object;
}

void data_katagodots_config::set_json_value  ( const QJsonObject& object )
{
    clear ();

    default_board_x_size = object [ "default_board_x_size" ].toString ( "0" ).toInt ();
    default_board_y_size = object [ "default_board_y_size" ].toString ( "0" ).toInt ();
}

void data_katagodots_config::clear ()
{
    default_board_x_size = 0;
    default_board_y_size = 0;
}
