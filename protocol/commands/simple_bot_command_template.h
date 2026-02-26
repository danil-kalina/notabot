
#ifndef SIMPLE_BOT_COMMAND_TEMPLATE_H
#define SIMPLE_BOT_COMMAND_TEMPLATE_H

#include "bot_command.h"
#include "simple_bot_command.h"
#include "text_bot_command.h"
#include "binary_bot_command.h"

#include <QDataStream>
#include <QIODevice>
#include <QDebug>
#include <QJsonObject>
#include <QJsonDocument>

template < bot_command t_command_id >
class simple_bot_command_template : public simple_bot_command
{
public:
    simple_bot_command_template ()
        : simple_bot_command ()
    {
        m_command_binary->name = simple_bot_command_template::name ();
        m_command_text->name = simple_bot_command_template::name ();
    }

public:
    int id () const Q_DECL_OVERRIDE
    {
        return enum_to_int ( t_command_id );
    }

    QString name () const Q_DECL_OVERRIDE
    {
        return enum_to_string ( t_command_id );
    }

    void send_request ( qintptr descriptor = -1 )
    {
        before_send_request ();

        simple_bot_command::send ( descriptor );
    }

    void send_string ( const QString& value, qintptr descriptor = -1 )
    {
        before_send_string ( value );

        simple_bot_command::send ( descriptor );
    }

    // void send_array ( const QByteArray& value, qintptr descriptor )
    // {
    //     send_array_before ( value );

    //     simple_bot_command::send_bin ( descriptor );
    // }

public:
    void receive ( const text_bot_command& command ) Q_DECL_OVERRIDE
    {
        if ( command.body.isEmpty () )
        {
            Q_EMIT on_request_from_server ();
            Q_EMIT on_request_from_client ( command.descriptor );
        }
        else
        {
            debug_string_value ( command.body );

            Q_EMIT on_string_from_server ( command.body );
            Q_EMIT on_string_from_client ( command.descriptor, command.body );
        }
    }

    void receive ( const binary_bot_command& command ) Q_DECL_OVERRIDE
    {
        QString version = read_version ( command );

        if ( version == "1" )
        {
            Q_EMIT on_request_from_server ();
            Q_EMIT on_request_from_client ( command.descriptor );
        }

        if ( version == "2" )
        {
            QString value = read_string ( command );

            debug_string_value ( value );

            Q_EMIT on_string_from_server ( value );
            Q_EMIT on_string_from_client ( command.descriptor, value );
        }

        // if ( version == "3" )
        // {
        //     QByteArray value = read_array ( command );

        //     qDebug ().noquote () << "array length" << value.length ();

        //     Q_EMIT on_array_from_server ( value );
        //     Q_EMIT on_array_from_client ( command.descriptor, value );
        // }
    }

    void parse ( binary_bot_command& command ) Q_DECL_OVERRIDE
    {
        QString version = read_version ( command );

        if ( version == "1" )
        {
            command.data_string = QString ( "request" );
        }
        else if ( version == "2" )
        {
            command.data_string = QString ( "string" );
        }
        // else if ( version == "3.0" )
        // {
        //     command.Data_String = QString ( "array" );
        // }
    }

private:
    void before_send_request ()
    {
        if ( m_use_text_protocol )
            m_command_text->body.clear ();
        else
        {
            QDataStream stream ( &m_command_binary->data, QIODevice::WriteOnly );
            simple_bot_command::setup_stream ( stream );

            stream << QString ( "1" );

            m_command_binary->data_string = QString ( "request" );
        }
    }

    void before_send_string ( const QString& value )
    {
        if ( m_use_text_protocol )
            m_command_text->body = value;
        else
        {
            QDataStream stream ( &m_command_binary->data, QIODevice::WriteOnly );
            simple_bot_command::setup_stream ( stream );

            stream << QString ( "2" );
            stream << value;

            m_command_binary->data_string = QString ( "string %1" ).arg ( value );
        }
    }

//     void send_array_before ( const QByteArray& value )
//     {
//         QDataStream stream ( &n_command::get_data (), QIODevice::WriteOnly );
//         n_command::setup_stream ( stream );

//         stream << QString ( "3.0" );
//         stream << value;

//         m_command.Data_String = QString ( "ARRAY length %1" ).arg ( value.length () );
//     }

private:
    QString read_version ( const binary_bot_command& command )
    {
        if ( command.data.isEmpty () )
            return "";

        QDataStream stream ( command.data );
        simple_bot_command::setup_stream ( stream );

        QString version;

        stream >> version;

        return version;
    }

    QString read_string ( const binary_bot_command& command )
    {
        if ( command.data.isEmpty () )
            return "";

        QDataStream stream ( command.data );
        simple_bot_command::setup_stream ( stream );

        QString version;
        QString value;

        stream >> version;

        if ( version == "2" )
            stream >> value;

        return value;
    }

//     QByteArray read_array ( const Data_MyCommand_Binary& command )
//     {
//         if ( command.Data.isEmpty () )
//             return "";

//         QDataStream stream ( command.Data );
//         simple_bot_command::setup_stream ( stream );

//         QString version;
//         QByteArray value;

//         stream >> version;

//         if ( version == "3.0" )
//             stream >> value;

//         return value;
//     }

    void debug_string_value ( const QString& value )
    {
        if ( !value.isEmpty () )
        {
            if ( value [ 0 ] == '{' )
            {
                QJsonDocument doc = QJsonDocument::fromJson ( value.toUtf8 () );

                qDebug ().noquote () << doc.toJson ( QJsonDocument::Indented );
            }
            else
                qDebug ().noquote () << value;
        }
    }
};

#endif
