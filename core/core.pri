
INCLUDEPATH += \
    $$PWD/ \
    $$PWD/logs \

DEPENDPATH += $${INCLUDEPATH}

HEADERS += \
    $$PWD/logs/debug_stream.h \
    $$PWD/logs/logger.h \
    $$PWD/app_defines.h \
    $$PWD/common_io.h \
    $$PWD/core.h \
    $$PWD/path_manager.h \
    $$PWD/singleton.h \

SOURCES += \
    $$PWD/logs/debug_stream.cpp \
    $$PWD/app_defines.cpp \
    $$PWD/common_io.cpp \
    $$PWD/core.cpp \
    $$PWD/path_manager.cpp \
