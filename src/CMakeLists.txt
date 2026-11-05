# Copyright 2026 Junbo Zheng
# SPDX-License-Identifier: Apache-2.0

# CLI core static library

# Reference port implementations live in ../ports/ — pick one via
# CONFIG_CLI_PLATFORM_*; they are outside src/ so Arduino (which compiles
# all of src/) does not pick them up alongside a user-provided port.
# CMAKE_CURRENT_SOURCE_DIR (not PROJECT_SOURCE_DIR) so add_subdirectory()
# consumers resolve the sibling dirs inside OpenCli itself.
set(CLI_LIB_SRCS cli.c ${CMAKE_CURRENT_SOURCE_DIR}/../ports/${CLI_PORT_SRC_FILE})

# Networking: transport + server + client (POSIX-only, live in ipc/ so
# build systems that glob src/ -- e.g. the Arduino library layout -- never
# pick them up; no per-file platform guards needed)
if(CONFIG_CLI_NET_ENABLE)
    if(CONFIG_CLI_NET_TRANSPORT_UNIX)
        list(APPEND CLI_LIB_SRCS ${CMAKE_CURRENT_SOURCE_DIR}/../ipc/cli_transport_unix.c)
    elseif(CONFIG_CLI_NET_TRANSPORT_MQ)
        list(APPEND CLI_LIB_SRCS ${CMAKE_CURRENT_SOURCE_DIR}/../ipc/cli_transport_mq.c)
    endif()

    if(CONFIG_CLI_NET_SERVER)
        list(APPEND CLI_LIB_SRCS ${CMAKE_CURRENT_SOURCE_DIR}/../ipc/cli_server.c)
    endif()

    if(CONFIG_CLI_NET_CLIENT)
        list(APPEND CLI_LIB_SRCS ${CMAKE_CURRENT_SOURCE_DIR}/../ipc/cli_client.c)
    endif()
endif()

add_library(cli_lib STATIC ${CLI_LIB_SRCS})

target_include_directories(cli_lib
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
    PUBLIC ${CMAKE_BINARY_DIR}
)

target_compile_options(cli_lib PUBLIC -Wall -Wextra -Werror)

# Sanitizers (Linux only — macOS clang ASan/UBSan have compatibility issues
# with termios raw mode and popen, causing illegal instruction or hangs)
set(SANITIZER_FLAGS "")
if(NOT APPLE)
    if(CONFIG_CLI_ASAN)
        list(APPEND SANITIZER_FLAGS -fsanitize=address -fno-omit-frame-pointer)
    endif()
    if(CONFIG_CLI_UBSAN)
        list(APPEND SANITIZER_FLAGS -fsanitize=undefined)
    endif()
endif()
if(SANITIZER_FLAGS)
    target_compile_options(cli_lib PUBLIC ${SANITIZER_FLAGS})
    target_link_options(cli_lib PUBLIC ${SANITIZER_FLAGS})
endif()

set_target_properties(cli_lib PROPERTIES OUTPUT_NAME cli)
