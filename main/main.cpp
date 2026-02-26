
#include "version.h"

#include "core.h"
#include "core_bot.h"
#include "bot_client_app_manager.h"
#include "bot_katagodots_manager.h"

#include <windows.h>
#include <QCoreApplication>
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
    core_bot::initialize ();

    core_bot::app ()->start ();
    core_bot::katagodots ()->start ();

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
