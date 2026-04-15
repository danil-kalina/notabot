
#include "core.h"
#include "core_bot.h"
#include "bot_client_manager.h"
#include "bot_client_app_manager.h"
#include "app_settings_connection.h"

#include <windows.h>
#include <QCoreApplication>
#include <QCommandLineParser>
#include <QTimer>
#include <iostream>
#include <future> // For std::async

// ---------------------------------------------------------------------------------------------------------------------------------------

void cleanup ();
BOOL WINAPI console_ctrl_handler ( DWORD type );

int main ( int argc, char *argv[] )
{
    QCoreApplication app ( argc, argv );

    if ( !SetConsoleCtrlHandler ( console_ctrl_handler, TRUE ) )
        qWarning() << "Could not set console control handler!";

    bool exit_flag = false;

    // Create an asynchronous task to monitor keyboard input
    auto future = std::async ( std::launch::async, [ &exit_flag ]
    {
        std::cout << "press 'q' and press 'enter' to quit." << std::endl << std::endl;
        char c;
        while ( std::cin.get ( c ) )
        {
            if ( c == 'q' || c == 'Q' )
            {
                exit_flag = true;
                break;
            }
        }
    });

    // Use a QTimer to periodically check the exitFlag
    QTimer exit_timer;
    exit_timer.setInterval ( 1000 );
    QObject::connect ( &exit_timer, &QTimer::timeout, [ &exit_flag ]
    {
        if ( exit_flag )
            cleanup ();
    });
    exit_timer.start ();

    core::initialize ();

    QCommandLineParser parser;

    QCommandLineOption local_option  ( QStringList () << "l" << "local", "is local" );
    QCommandLineOption port_option   ( QStringList () << "p" << "port", "server port", "port" );
    QCommandLineOption secret_option ( QStringList () << "s" << "secret", "sercet sentence", "secret" );

    parser.addOption ( local_option );
    parser.addOption ( port_option );
    parser.addOption ( secret_option );
    parser.process ( app );

    bool is_local = parser.isSet ( local_option );

    if ( parser.isSet ( port_option ) )
        core::settings_connection ()->bot_port = parser.value ( port_option );
    if ( parser.isSet ( secret_option ) )
        core::settings_connection ()->bot_secret_sentence = parser.value ( secret_option );

    core_bot::initialize ();

    if ( is_local )
    {
        QObject::connect ( core_bot::client (), &bot_client_manager::on_disconnected, [ &exit_flag ] { exit_flag = true; });
        QObject::connect ( core_bot::client (), &bot_client_manager::on_error, [ &exit_flag ] { exit_flag = true; });
    }

    core_bot::app ()->start ();

    return app.exec ();
}

// ---------------------------------------------------------------------------------------------------------------------------------------

void cleanup ()
{
    core_bot::destroy ();
    core::destroy ();
    QCoreApplication::exit ();
}

BOOL WINAPI console_ctrl_handler ( DWORD type )
{
    switch ( type )
    {
        case CTRL_CLOSE_EVENT:
            cleanup ();
            return TRUE;
        default:
            return FALSE;
    }
}
