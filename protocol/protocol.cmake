
# Фиксируем путь к текущей папке модуля протокола
set(PROTOCOL_MODULE_DIR ${CMAKE_CURRENT_LIST_DIR})

# --- 1. Пути поиска заголовочных файлов (INCLUDEPATH) ---
target_include_directories(${MY_TARGET} PRIVATE
    "${PROTOCOL_MODULE_DIR}/commands"
)

# --- 2. Исходный код и заголовки (HEADERS + SOURCES) ---
target_sources(${MY_TARGET} PRIVATE
    # Заголовки (HEADERS)
    "${PROTOCOL_MODULE_DIR}/commands/bot_command.h"
    "${PROTOCOL_MODULE_DIR}/commands/common_bot_command.h"
    "${PROTOCOL_MODULE_DIR}/commands/common_bot_hash.h"
    "${PROTOCOL_MODULE_DIR}/commands/simple_bot_command.h"
    "${PROTOCOL_MODULE_DIR}/commands/simple_bot_command_template.h"
    "${PROTOCOL_MODULE_DIR}/commands/binary_bot_command.h"
    "${PROTOCOL_MODULE_DIR}/commands/text_bot_command.h"

    # Исходники (SOURCES)
    "${PROTOCOL_MODULE_DIR}/commands/bot_command.cpp"
    "${PROTOCOL_MODULE_DIR}/commands/common_bot_hash.cpp"
    "${PROTOCOL_MODULE_DIR}/commands/simple_bot_command.cpp"
    "${PROTOCOL_MODULE_DIR}/commands/binary_bot_command.cpp"
    "${PROTOCOL_MODULE_DIR}/commands/text_bot_command.cpp"
)