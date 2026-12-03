cmake_minimum_required(VERSION 4.2)

project("example"
    LANGUAGES C CXX
    VERSION 0.0.0.1
    DESCRIPTION "Example project"
    HOMEPAGE_URL "https://github.com/VerMishelb/"
)
if (MSVC)
    add_compile_options("/utf-8")
endif()

option(OPT_STATIC_MSVCRT "Use static Visual C++ Runtime library." ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)
set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED TRUE)
# list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>$<$<NOT:$<BOOL:${OPT_STATIC_MSVCRT}>>:DLL>")

###############
# Dependencies
###############


##########
# Targets
##########

string(TIMESTAMP RC_YEAR "%Y")
if (WIN32)
    configure_file(
        src/app.exe.manifest.in
        src/app.exe.manifest
        @ONLY
    )
    configure_file(
        src/app.rc.in
        src/app.rc
        @ONLY
    )
endif()

# Project
add_executable(${PROJECT_NAME})
target_compile_definitions(${PROJECT_NAME} PUBLIC NO_ICON)
target_compile_options(${PROJECT_NAME} PUBLIC "$<$<CXX_COMPILER_ID:MSVC>:/Zc:preprocessor>")
target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)
target_sources(${PROJECT_NAME} PRIVATE
    src/main.cpp
    "$<${WIN32}:${PROJECT_BINARY_DIR}/src/app.exe.manifest>"
    "$<${WIN32}:${PROJECT_BINARY_DIR}/src/app.rc>"
)