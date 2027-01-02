
# Фиксируем путь к текущей папке модуля (работает даже для папок уровнем выше)
set(DATA_BOT_MODULE_DIR ${CMAKE_CURRENT_LIST_DIR})

# --- 1. Пути поиска заголовочных файлов (INCLUDEPATH) ---
target_include_directories(${MY_TARGET} PRIVATE
    "${DATA_BOT_MODULE_DIR}"
)

# --- 2. Исходный код и заголовки (HEADERS + SOURCES) ---
target_sources(${MY_TARGET} PRIVATE
    # Заголовки (HEADERS)
    "${DATA_BOT_MODULE_DIR}/bot_state.h"
    "${DATA_BOT_MODULE_DIR}/data_bot_dot.h"
    "${DATA_BOT_MODULE_DIR}/data_bot_json_base.h"
    "${DATA_BOT_MODULE_DIR}/data_bot_app_state.h"
    "${DATA_BOT_MODULE_DIR}/data_bot_battle_rules.h"
    "${DATA_BOT_MODULE_DIR}/data_bot_player_challenge.h"
    "${DATA_BOT_MODULE_DIR}/data_bot_setup_battle_player_status.h"
    "${DATA_BOT_MODULE_DIR}/data_bot_start_position.h"
    "${DATA_BOT_MODULE_DIR}/data_katagodots_config.h"
    "${DATA_BOT_MODULE_DIR}/data_oppai_config.h"

    # Исходники (SOURCES)
    "${DATA_BOT_MODULE_DIR}/bot_state.cpp"
    "${DATA_BOT_MODULE_DIR}/data_bot_dot.cpp"
    "${DATA_BOT_MODULE_DIR}/data_bot_json_base.cpp"
    "${DATA_BOT_MODULE_DIR}/data_bot_app_state.cpp"
    "${DATA_BOT_MODULE_DIR}/data_bot_battle_rules.cpp"
    "${DATA_BOT_MODULE_DIR}/data_bot_player_challenge.cpp"
    "${DATA_BOT_MODULE_DIR}/data_bot_setup_battle_player_status.cpp"
    "${DATA_BOT_MODULE_DIR}/data_bot_start_position.cpp"
    "${DATA_BOT_MODULE_DIR}/data_katagodots_config.cpp"
    "${DATA_BOT_MODULE_DIR}/data_oppai_config.cpp"
)