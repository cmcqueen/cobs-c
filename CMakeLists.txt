cmake_minimum_required(VERSION 3.20)
project("cobs"
LANGUAGES C
DESCRIPTION "Consistent Overhead Byte Stuffing encoding/decoding library"
VERSION 0.6.1)

include(GNUInstallDirs)
include(CTest)
include(CMakePackageConfigHelpers)

option(BUILD_SHARED_LIBS "Build cobs as a shared library" ON)

add_library(cobs "")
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

set(cobs_cmake_config_dir "${CMAKE_INSTALL_LIBDIR}/cmake/cobs")
configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/cobsConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/cobsConfig.cmake"
    INSTALL_DESTINATION "${cobs_cmake_config_dir}"
)
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/cobsConfigVersion.cmake"
    VERSION "${PROJECT_VERSION}"
    COMPATIBILITY SameMajorVersion
)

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
    DESTINATION "${cobs_cmake_config_dir}"
)
install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/cobsConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/cobsConfigVersion.cmake"
    DESTINATION "${cobs_cmake_config_dir}"
)
