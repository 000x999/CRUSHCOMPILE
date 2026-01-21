cmake_minimum_required(VERSION 3.20)
project(crushcompile LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

find_package(OpenMP)

file(GLOB_RECURSE CRUSHCOMPILE_IMPL_SOURCES CONFIGURE_DEPENDS
  ${CMAKE_CURRENT_SOURCE_DIR}/core/impl/lexer_core_impl/*.cpp
)

file(GLOB_RECURSE CRUSHCOMPILE_TEST_SOURCES CONFIGURE_DEPENDS
  ${CMAKE_CURRENT_SOURCE_DIR}/test_bed/src/*.cpp
)

add_executable(CRUSHCOMPILE
  ${CRUSHCOMPILE_TEST_SOURCES}
  ${CRUSHCOMPILE_IMPL_SOURCES}
)

target_include_directories(CRUSHCOMPILE PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}/core
  ${CMAKE_CURRENT_SOURCE_DIR}/core/include
)

target_compile_definitions(CRUSHCOMPILE PRIVATE
  USE_AVX256=$<BOOL:${USE_AVX256}>
  DEBUG=$<BOOL:${DEBUG_CPPDL}>
)

if(MSVC)
  target_compile_options(CRUSHCOMPILE PRIVATE /W4 /O2)
  if(USE_AVX256)
    target_compile_options(CRUSHCOMPILE PRIVATE /arch:AVX2)
  endif()
else()
  target_compile_options(CRUSHCOMPILE PRIVATE
    -Wall -Wextra -Wpedantic
    -O3 -march=native
  )
endif()

if(OpenMP_CXX_FOUND)
  target_link_libraries(CRUSHCOMPILE PRIVATE OpenMP::OpenMP_CXX)
endif()

if(WIN32)
  add_custom_target(run
    COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/run.bat"
    DEPENDS CRUSHCOMPILE
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    COMMENT "Building and running CRUSHCOMPILE via run.bat"
  )
endif()
