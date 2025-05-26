cmake_minimum_required(VERSION 3.24)

project(
    PandorasBox LANGUAGES CXX
    DESCRIPTION "A box of koality tools"
)

include(cmake/PandorasBox.cmake)

# Configure variables

include(GNUInstallDirs)

set(
    PANDORASBOX_HEADERS
    include/pandorasbox/cache.hpp
    include/pandorasbox/config.hpp
    include/pandorasbox/core.hpp
    include/pandorasbox/crypto.hpp
    include/pandorasbox/dll_monitor.hpp
    include/pandorasbox/globals.hpp
    include/pandorasbox/logger.hpp
    include/pandorasbox/hook.hpp
    include/pandorasbox/http_client.hpp
    include/pandorasbox/io.hpp
    include/pandorasbox/ipc.hpp
    include/pandorasbox/loader.hpp
    include/pandorasbox/patcher.hpp
    include/pandorasbox/paths.hpp
    include/pandorasbox/util.hpp
    include/pandorasbox/win_util.hpp
)

set(
    PANDORASBOX_SOURCES
    src/pandorasbox/cache.cpp
    src/pandorasbox/core.cpp
    src/pandorasbox/crypto.cpp
    src/pandorasbox/dll_monitor.cpp
    src/pandorasbox/globals.cpp
    src/pandorasbox/logger.cpp
    src/pandorasbox/hook.cpp
    src/pandorasbox/http_client.cpp
    src/pandorasbox/io.cpp
    src/pandorasbox/ipc.cpp
    src/pandorasbox/loader.cpp
    src/pandorasbox/ntapi.hpp
    src/pandorasbox/patcher.cpp
    src/pandorasbox/paths.cpp
    src/pandorasbox/util.cpp
    src/pandorasbox/win_util.cpp
)

add_library(PandorasBox OBJECT ${PANDORASBOX_HEADERS} ${PANDORASBOX_SOURCES})

# Configure dependencies

## Cpr - https://github.com/libcpr/cpr/
fetch_library(cpr libcpr/cpr 1.10.1)

## Json - https://github.com/nlohmann/json
fetch_library(nlohmann_json nlohmann/json v3.11.2)

## Polyhook2 - https://github.com/stevemk14ebr/PolyHook_2_0
set(POLYHOOK_FEATURE_INLINENTD OFF)
set(POLYHOOK_FEATURE_EXCEPTION OFF)
fetch_library(PolyHook_2 stevemk14ebr/PolyHook_2_0 71d273463a3c4e30ec0a4031c4b477b85ea773fb)

## Spdlog - https://github.com/gabime/spdlog
fetch_library(spdlog gabime/spdlog v1.11.0)

## Miniz - https://github.com/richgel999/miniz
fetch_library(miniz richgel999/miniz 3.0.2)

## WinReg - https://github.com/GiovanniDicanio/WinReg
fetch_library(WinReg acidicoala/WinReg b86786c6845a4a03a2e66a456cd65ec77069a7c4)

# Setup PandorasBox exports
target_include_directories(
    PandorasBox PUBLIC
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include;${CMAKE_CURRENT_SOURCE_DIR}/src>"
    "$<INSTALL_INTERFACE:include>"
)

set(PCH_PATH ${CMAKE_CURRENT_SOURCE_DIR}/include/pandorasbox/pch.hpp)
target_precompile_headers(PandorasBox PUBLIC "$<$<COMPILE_LANGUAGE:CXX>:${PCH_PATH}>")

install(
    TARGETS PandorasBox DESTINATION ${LIB_INSTALL_DIR}
    INCLUDES ${PANDORASBOX_HEADERS} DESTINATION ${INCLUDE_INSTALL_DIR}
)

# Exports Generator

add_executable(exports_generator src/exports_generator/exports_generator.cpp)

target_link_libraries(exports_generator PUBLIC PandorasBox)
