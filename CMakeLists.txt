cmake_minimum_required(VERSION 3.20)
project("cobs"
LANGUAGES C
DESCRIPTION "Consistent Overhead Byte Stuffing encoding/decoding library"
VERSION 0.6.1)

include(GNUInstallDirs)
include(CTest)

add_library(cobs SHARED "")
target_sources(cobs PRIVATE cobs.c cobsr.c cobs.h cobsr.h)
target_include_directories(cobs PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/cobs>
)
set_target_properties(cobs PROPERTIES
    PUBLIC_HEADER "cobs.h;cobsr.h"
    VERSION 2.2.0
    SOVERSION 2
    WINDOWS_EXPORT_ALL_SYMBOLS ON
)

configure_file(cobs.pc.in cobs.pc @ONLY)

if(BUILD_TESTING)
    add_subdirectory(tests-c)
endif()

install(TARGETS cobs
    EXPORT cobsTargets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/${PROJECT_NAME}
)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.pc
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)

install(EXPORT cobsTargets
    FILE cobsTargets.cmake
    NAMESPACE cobs::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/cobs
)
