cmake_minimum_required(VERSION 3.20)

project(
    ApwBrowserBridge
    DESCRIPTION "Communicate Between APW rust tui/cli and browser extension to work as password manager"
    LANGUAGES CXX
)

find_package(PkgConfig REQUIRED)

pkg_check_modules(JSON REQUIRED IMPORT_TARGET nlohmann_json)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(native-host
    src/main.cpp
    src/ApwClient.cpp
    src/Dispatcher.cpp
    src/NativeMessaging.cpp
)

target_include_directories(native-host
    PRIVATE
        ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(native-host
    PRIVATE
        PkgConfig::JSON
)