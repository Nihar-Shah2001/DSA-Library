cmake_minimum_required(VERSION 3.16)
project(DSA_Library VERSION 1.0.0 LANGUAGES CXX)

include(CMakePackageConfigHelpers)
include(GNUInstallDirs)

# Build the demo and tests only when this is the top-level project, not when
# it is pulled in with add_subdirectory() or FetchContent.
if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
  set(DSA_IS_TOP_LEVEL ON)
else()
  set(DSA_IS_TOP_LEVEL OFF)
endif()
option(DSA_BUILD_EXAMPLES "Build the demo program" ${DSA_IS_TOP_LEVEL})
option(DSA_BUILD_TESTS "Build the tests" ${DSA_IS_TOP_LEVEL})
option(DSA_INSTALL "Add the install target" ${DSA_IS_TOP_LEVEL})
option(DSA_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)

# The library itself: headers only, so there is nothing to compile.
add_library(dsa INTERFACE)
add_library(dsa::dsa ALIAS dsa)
target_include_directories(dsa INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
target_compile_features(dsa INTERFACE cxx_std_17)

# Warnings for the demo and tests only, never for users of the library.
add_library(dsa_warnings INTERFACE)
if(MSVC)
  target_compile_options(dsa_warnings INTERFACE /W4 $<$<BOOL:${DSA_WARNINGS_AS_ERRORS}>:/WX>)
else()
  # Sizes and indices are plain int throughout, so sign conversions are expected.
  target_compile_options(dsa_warnings INTERFACE
    -Wall -Wextra -Wpedantic -Wconversion -Wno-sign-conversion
    $<$<BOOL:${DSA_WARNINGS_AS_ERRORS}>:-Werror>)
endif()

if(DSA_BUILD_EXAMPLES OR DSA_BUILD_TESTS)
  enable_testing()
endif()
if(DSA_BUILD_EXAMPLES)
  add_subdirectory(examples)
endif()
if(DSA_BUILD_TESTS)
  add_subdirectory(tests)
endif()

# cmake --install, after which other projects can use find_package(dsa).
if(DSA_INSTALL)
  set(DSA_CMAKE_DIR ${CMAKE_INSTALL_LIBDIR}/cmake/dsa)
  install(DIRECTORY include/dsa DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
  install(TARGETS dsa EXPORT dsaConfig)
  install(EXPORT dsaConfig NAMESPACE dsa:: DESTINATION ${DSA_CMAKE_DIR})
  write_basic_package_version_file(${PROJECT_BINARY_DIR}/dsaConfigVersion.cmake
    COMPATIBILITY SameMajorVersion ARCH_INDEPENDENT)
  install(FILES ${PROJECT_BINARY_DIR}/dsaConfigVersion.cmake DESTINATION ${DSA_CMAKE_DIR})
endif()
