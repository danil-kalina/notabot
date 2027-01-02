
INCLUDEPATH += \
    $$PWD/ \

DEPENDPATH += $${INCLUDEPATH}

HEADERS += \
    $$PWD/core_bot.h \
    $$PWD/bot_client_app_manager.h \
    $$PWD/bot_client_playing_manager.h \
    $$PWD/bot_client_setup_battle_manager.h \
    $$PWD/bot_client_waiting_player_manager.h \
    $$PWD/bot_client_base_manager.h \
    $$PWD/bot_client_manager.h \
    $$PWD/bot_client_commands_handler.h \
    $$PWD/bot_engine_backend.h \
    $$PWD/bot_katagodots_backend.h \
    $$PWD/bot_oppai_backend.h \
    $$PWD/bot_katagodots_manager.h \

SOURCES += \
    $$PWD/core_bot.cpp \
    $$PWD/bot_client_app_manager.cpp \
    $$PWD/bot_client_playing_manager.cpp \
    $$PWD/bot_client_setup_battle_manager.cpp \
    $$PWD/bot_client_waiting_player_manager.cpp \
    $$PWD/bot_client_base_manager.cpp \
    $$PWD/bot_client_manager.cpp \
    $$PWD/bot_client_commands_handler.cpp \
    $$PWD/bot_katagodots_backend.cpp \
    $$PWD/bot_oppai_backend.cpp \
    $$PWD/bot_katagodots_manager.cpp \
