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
option(OPT_WIN32_MANIFEST "Use manifest file when building for Windows." ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)
set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED TRUE)
set(CMAKE_CXX_EXTENSIONS OFF)
# list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>$<$<NOT:$<BOOL:${OPT_STATIC_MSVCRT}>>:DLL>")

###############
# Dependencies
###############


##########
# Targets
##########

# Project
add_executable(${PROJECT_NAME})
target_compile_definitions(${PROJECT_NAME} PUBLIC NO_ICON)
target_compile_options(${PROJECT_NAME} PUBLIC "$<$<CXX_COMPILER_ID:MSVC>:/Zc:preprocessor>")
target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)
target_sources(${PROJECT_NAME} PRIVATE
    src/main.cpp
)
string(TIMESTAMP RC_YEAR "%Y")
if (WIN32)
    if (MINGW)
        target_link_libraries(${PROJECT_NAME} PRIVATE stdc++exp) # gcc не умеет print.
        # -static-libstdc++ -static-libgcc
        target_link_options(${PROJECT_NAME} PRIVATE -static)
    endif()
    if (OPT_WIN32_MANIFEST)
        target_include_directories(${PROJECT_NAME} PUBLIC
            ${CMAKE_CURRENT_SOURCE_DIR}/src/rc
        )
        configure_file(
            src/rс/app.exe.manifest.in
            src/rс/app.exe.manifest
            @ONLY
        )
        configure_file(
            src/rс/app.rc.in
            src/rс/app.rc
            @ONLY
        )
        target_sources(${PROJECT_NAME} PRIVATE
            "${PROJECT_BINARY_DIR}/src/rс/app.exe.manifest"
            "${PROJECT_BINARY_DIR}/src/rс/app.rc"
        )
    endif()
endif()