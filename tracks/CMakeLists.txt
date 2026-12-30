cmake_minimum_required(VERSION 3.15)
project(wptc_track C)

set(CMAKE_C_STANDARD 99)

if(MSVC)
    add_compile_options(/utf-8)
endif()

find_package(Cairo QUIET)

if(NOT Cairo_FOUND)
    find_package(unofficial-cairo CONFIG QUIET)
endif()

if(NOT Cairo_FOUND AND NOT TARGET unofficial::cairo::cairo)
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(CAIRO REQUIRED IMPORTED_TARGET cairo)
endif()

set(SOURCES
    atcf.c
    hurdat.c
    hurdat2.c
    jma.c
    md.c
    scales.c
    tab.c
    tcr.c
    template.c
    track.c
)

add_executable(track ${SOURCES})

target_compile_definitions(track PRIVATE _USE_MATH_DEFINES)

target_include_directories(track PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

if(MSVC)
    target_compile_definitions(track PRIVATE _CRT_SECURE_NO_WARNINGS)
    target_include_directories(track PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/msvc_compat)
endif()

if(TARGET PkgConfig::CAIRO)
    target_link_libraries(track PRIVATE PkgConfig::CAIRO)
elseif(TARGET unofficial::cairo::cairo)
    target_link_libraries(track PRIVATE unofficial::cairo::cairo)
elseif(TARGET Cairo::Cairo)
    target_link_libraries(track PRIVATE Cairo::Cairo)
elseif(DEFINED CAIRO_LIBRARIES)
    target_include_directories(track PRIVATE ${CAIRO_INCLUDE_DIRS})
    target_link_directories(track PRIVATE ${CAIRO_LIBRARY_DIRS})
    target_link_libraries(track PRIVATE ${CAIRO_LIBRARIES})
else()
    target_include_directories(track PRIVATE ${Cairo_INCLUDE_DIRS})
    target_link_directories(track PRIVATE ${Cairo_LIBRARY_DIRS})
    target_link_libraries(track PRIVATE ${Cairo_LIBRARIES})
endif()

if(UNIX AND NOT APPLE)
    target_link_libraries(track PRIVATE m)
endif()

set_target_properties(track PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_CURRENT_SOURCE_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_CURRENT_SOURCE_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO "${CMAKE_CURRENT_SOURCE_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL "${CMAKE_CURRENT_SOURCE_DIR}"
)
