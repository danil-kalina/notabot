
INCLUDEPATH += \
    $$PWD/

DEPENDPATH += $${INCLUDEPATH}

HEADERS += \
    $$PWD/base/app_settings_base.h \
    $$PWD/base/app_settings_param.h \
    $$PWD/base/app_settings_storage.h \
    $$PWD/app_settings.h \
    $$PWD/app_settings_connection.h \
    $$PWD/app_settings_main.h \

SOURCES += \
    $$PWD/base/app_settings_base.cpp \
    $$PWD/base/app_settings_storage.cpp \
    $$PWD/app_settings.cpp \
