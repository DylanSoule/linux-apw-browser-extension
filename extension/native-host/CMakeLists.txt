cmake_minimum_required(VERSION 3.20)

project(
    ApwBrowserBridge
    DESCRIPTION "Communicate Between APW rust tui/cli and browser extension to work as password manager"
    LANGUAGEs CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(apw-browser/native-host 
    src/
)


target_include_directories(apw-browser/native-host
    PRIVATE
        ${PROJECT_SOURCE_DIR}/src
)