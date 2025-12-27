# Set the minimum CMake version required
cmake_minimum_required(VERSION 3.16)

# Set the project name
project(LocalChatClient LANGUAGES CXX)

# Use C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Qt 6 Configuration ---

# Enable Qt's automatic tools
set(CMAKE_AUTOMOC ON)  # For Q_OBJECT macro
set(CMAKE_AUTOUIC ON)  # For .ui files
set(CMAKE_AUTORCC ON)  # For .qrc files

# Find the Qt 6 packages. We need:
# - Core: Base framework
# - Widgets: For the GUI
# - Network: For the TCP client socket
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Network)

# --------------------------

# Define all your source files
set(CLIENT_SOURCES
    main.cpp
    mainwindow.cpp
    client.cpp
    chatwindow.cpp
    createchatdialog.cpp
    joinchatdialog.cpp
    utils/chatid_generator.cpp
    utils/timestamp.cpp
    resources.qrc
)

# Add the executable target
add_executable(client ${CLIENT_SOURCES})

# Include directories for your headers
target_include_directories(client PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/utils"
)

# Link the required Qt 6 libraries
target_link_libraries(client PRIVATE
    Qt6::Core
    Qt6::Widgets
    Qt6::Network
)

# --- Optional but Recommended ---

# Tell CMake where to put the final client.exe
set_target_properties(client PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)