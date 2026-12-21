cmake_minimum_required(VERSION 3.20)

project(lore
  VERSION 0.1.0
  DESCRIPTION "Lightweight Oliveira Rendering Engine"
  LANGUAGES C CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

option(LORE_BUILD_SAMPLES "Build the programs in '/samples'" OFF)
option(LORE_SANITIZE
  "Build with AddressSanitizer + UBsan (libasan libubsan)" OFF)

# optional features (opt-in)
# throws std::logic_error("... not compiled in")
option(LORE_WITH_TEXT "Text support (FreeType)" OFF)
option(LORE_WITH_AUDIO "Audio support (miniaudio)" OFF)

add_library(lore_compile_options INTERFACE)
target_compile_options(lore_compile_options
INTERFACE
  $<$<CXX_COMPILER_ID:GNU>:
    -Wall
    -Wextra
    -Wconversion
    -Wsign-conversion
    -Weffc++
  >
  $<$<CXX_COMPILER_ID:Clang>:
    -Wall
    -Wextra
    -Wconversion
    -Wsign-conversion
  >
  $<$<CXX_COMPILER_ID:MSVC>:
    /W4
    /permissive-
  >
)

if(LORE_SANITIZE)
  if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(lore_compile_options
    INTERFACE
      -fsanitize=address,undefined
      -fno-omit-frame-pointer
    )
    target_link_options(lore_compile_options
    INTERFACE
      -fsanitize=address,undefined
    )
  else()
    message(WARNING
      "LORE_SANITIZE is enabled, but sanitizers are only configured for GCC and Clang."
    )
  endif()
endif()

# dependencies
set(LORE_OWL_DIR ${CMAKE_CURRENT_SOURCE_DIR}/vendors/owl)

if(NOT EXISTS ${LORE_OWL_DIR}/CMakeLists.txt)
  message(FATAL_ERROR
    "owl submodule is missing. Run: git submodule update --init --recursive")
endif()

set(OWL_BUILD_SAMPLES OFF)
add_subdirectory(${LORE_OWL_DIR} ${CMAKE_BINARY_DIR}/owl)

if(LORE_WITH_TEXT)
  find_package(Freetype REQUIRED)
endif()

if(LORE_WITH_AUDIO)
  find_package(Threads REQUIRED) # miniaudio uses threads and dlopen
endif()

add_subdirectory(src)

if(LORE_BUILD_SAMPLES)
  add_subdirectory(samples)
  message("Samples included")
endif()
