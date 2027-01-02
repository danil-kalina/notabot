
INCLUDEPATH += \
    $$PWD/ \

DEPENDPATH += $${INCLUDEPATH}

HEADERS += \
    $$PWD/bot_state.h \
    $$PWD/data_bot_dot.h \
    $$PWD/data_bot_json_base.h \
    $$PWD/data_bot_app_state.h \
    $$PWD/data_bot_battle_rules.h \
    $$PWD/data_bot_player_challenge.h \
    $$PWD/data_bot_setup_battle_player_status.h \
    $$PWD/data_bot_start_position.h \
    $$PWD/data_katagodots_config.h \
    $$PWD/data_oppai_config.h \

SOURCES += \
    $$PWD/bot_state.cpp \
    $$PWD/data_bot_dot.cpp \
    $$PWD/data_bot_json_base.cpp \
    $$PWD/data_bot_app_state.cpp \
    $$PWD/data_bot_battle_rules.cpp \
    $$PWD/data_bot_player_challenge.cpp \
    $$PWD/data_bot_setup_battle_player_status.cpp \
    $$PWD/data_bot_start_position.cpp \
    $$PWD/data_katagodots_config.cpp \
    $$PWD/data_oppai_config.cpp \
