
INCLUDEPATH += \
    $$PWD/commands \

DEPENDPATH += $${INCLUDEPATH}

HEADERS += \
    $$PWD/commands/bot_command.h \
    $$PWD/commands/common_bot_command.h \
    $$PWD/commands/common_bot_hash.h \
    $$PWD/commands/simple_bot_command.h \
    $$PWD/commands/simple_bot_command_template.h \
    $$PWD/commands/binary_bot_command.h \
    $$PWD/commands/text_bot_command.h \

SOURCES += \
    $$PWD/commands/bot_command.cpp \
    $$PWD/commands/common_bot_hash.cpp \
    $$PWD/commands/simple_bot_command.cpp \
    $$PWD/commands/binary_bot_command.cpp \
    $$PWD/commands/text_bot_command.cpp \
