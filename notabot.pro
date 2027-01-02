
# CONFIG(debug, debug|release) {
# TARGET = "notabot_debug"
# }

CONFIG(release, debug|release) {
TARGET = "notabot"
}

TEMPLATE = app
DESTDIR = ../bin_app

QT -= gui
QT += core
QT += websockets

win32: RC_FILE  = $$PWD/main/main.rc

# CONFIG -= app_bundle
CONFIG += c++17
CONFIG += sdk_no_version_check
CONFIG += console

# !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

DEFINES += USE_PORTABLE # Save data next to exe

# !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

# Windows thinks that our application is Trojan
CONFIG(release, debug|release) {
    win32-msvc* {
        QMAKE_CXXFLAGS += /W3 /O2
        QMAKE_LFLAGS += /INCREMENTAL:NO
    }
    # /W4 - higher warnings level
    # /O2 - optimisation
    # /INCREMENTAL:NO - flag to disable incremental linking
}

include( $$PWD/app_settings/app_settings.pri )
include( $$PWD/core/core.pri )
include( $$PWD/core_bot/core_bot.pri )
include( $$PWD/core_bot/data_bot/data_bot.pri )
include( $$PWD/protocol/protocol.pri )

# ---------------------------------------------------------------------------------------------------------------------

INCLUDEPATH += \
    $$PWD/main/ \

DEPENDPATH += $${INCLUDEPATH}

HEADERS += \
    $$PWD/main/version.h \

SOURCES += \
    $$PWD/main/main.cpp \
