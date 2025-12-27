cmake_minimum_required(VERSION 3.16)
project(oops_server LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SERVER_SOURCES
    main.cpp
    core/server.cpp
    core/chatroom.cpp
    core/clientsession.cpp
    core/logger.cpp
    utils/config_loader.cpp
    utils/file_manager.cpp
    utils/string_utils.cpp
    utils/timestamp.cpp
)

add_executable(server ${SERVER_SOURCES})

# use absolute paths
target_include_directories(server PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/includes"
    "${CMAKE_CURRENT_SOURCE_DIR}/core"
    "${CMAKE_CURRENT_SOURCE_DIR}/utils"
)

if (WIN32)
    target_compile_definitions(server PRIVATE _WIN32_WINNT=0x0A00)
    target_link_libraries(server PRIVATE ws2_32)
endif()
