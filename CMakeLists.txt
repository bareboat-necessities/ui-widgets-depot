cmake_minimum_required(VERSION 3.22)
project(uwd VERSION 0.1.0 LANGUAGES CXX DESCRIPTION "Marine instruments and touch controls for Vulkan and SDL2")

option(UWD_BUILD_VULKAN "Build the Vulkan renderer" ON)
option(UWD_BUILD_SDL2 "Build the SDL2 input adapter" ON)
option(UWD_BUILD_EXAMPLES "Build the snapshot tool and, with Vulkan and SDL2, the showcase" ${PROJECT_IS_TOP_LEVEL})
option(UWD_BUILD_TESTS "Build the tests" ${PROJECT_IS_TOP_LEVEL})
option(UWD_INSTALL "Add the install rules" ${PROJECT_IS_TOP_LEVEL})
option(UWD_WERROR "Treat compiler warnings as errors" OFF)
set(UWD_SANITIZE "" CACHE STRING
    "Sanitizers to build with, such as address,undefined (the same as ON), leak, thread or memory")
string(TOUPPER "${UWD_SANITIZE}" sanitize)
if(sanitize MATCHES "^(ON|TRUE|YES|Y|1)$")
  set(UWD_SANITIZE address,undefined)
endif()

if(PROJECT_IS_TOP_LEVEL AND NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

include(GNUInstallDirs)

function(uwd_configure target)
  target_compile_features(${target} PUBLIC cxx_std_20)
  set_target_properties(${target} PROPERTIES CXX_EXTENSIONS OFF POSITION_INDEPENDENT_CODE ON)
  if(MSVC)
    # The sources hold UTF-8 text.
    target_compile_options(${target} PRIVATE /W4 /utf-8 $<$<BOOL:${UWD_WERROR}>:/WX>)
    target_compile_definitions(${target} PRIVATE NOMINMAX _CRT_SECURE_NO_WARNINGS)
  else()
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Wconversion $<$<BOOL:${UWD_WERROR}>:-Werror>)
  endif()
  if(UWD_SANITIZE)
    set(checks ${UWD_SANITIZE})
    if(checks MATCHES "undefined")
      string(APPEND checks ",float-cast-overflow") # Not part of "undefined".
    endif()
    target_compile_options(${target} PRIVATE -fsanitize=${checks} -fno-sanitize-recover=all -fno-omit-frame-pointer)
    target_link_options(${target} PUBLIC -fsanitize=${UWD_SANITIZE}) # Applications need the runtime too.
  endif()
endfunction()

# uwd::core, uwd::vulkan and uwd::sdl2.
function(uwd_library name)
  add_library(uwd_${name} STATIC ${ARGN})
  add_library(uwd::${name} ALIAS uwd_${name})
  uwd_configure(uwd_${name})
  set_target_properties(uwd_${name} PROPERTIES EXPORT_NAME ${name})
  target_include_directories(uwd_${name} PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
  target_include_directories(uwd_${name} PRIVATE src) # For headers such as text/shaping.hpp.
endfunction()

uwd_library(core
  src/text/language.cpp
  src/text/shaping.cpp
  src/text/text.cpp
  src/graphics/painter.cpp
  src/graphics/software_renderer.cpp
  src/ui/ui.cpp
  src/ui/widget.cpp
  src/layout/layout.cpp
  src/layout/scroll_view.cpp
  src/layout/stack.cpp
  src/controls/button.cpp
  src/controls/caption.cpp
  src/controls/choices.cpp
  src/controls/control.cpp
  src/controls/form.cpp
  src/controls/keyboard.cpp
  src/controls/menu.cpp
  src/controls/network_input.cpp
  src/controls/tabs.cpp
  src/controls/text_input.cpp
  src/instruments/circular_gauge.cpp
  src/instruments/environment_gauges.cpp
  src/instruments/ins_gauges.cpp
  src/instruments/marine_gauges.cpp
  src/instruments/numeric_display.cpp
  src/instruments/time_series_chart.cpp
  src/instruments/wind_instrument.cpp)
set(uwd_libraries uwd_core)

if(UWD_BUILD_VULKAN)
  find_package(Vulkan REQUIRED)
  uwd_library(vulkan src/vulkan/vulkan_renderer.cpp)
  target_link_libraries(uwd_vulkan PUBLIC uwd_core Vulkan::Vulkan)
  list(APPEND uwd_libraries uwd_vulkan)
endif()

if(UWD_BUILD_SDL2)
  if(NOT TARGET SDL2::SDL2 AND NOT TARGET SDL2::SDL2-static) # An application may build SDL itself.
    find_package(SDL2 REQUIRED CONFIG)
  endif()
  uwd_library(sdl2 src/sdl2/sdl2_input.cpp)
  target_link_libraries(uwd_sdl2 PUBLIC uwd_core $<IF:$<TARGET_EXISTS:SDL2::SDL2>,SDL2::SDL2,SDL2::SDL2-static>)
  list(APPEND uwd_libraries uwd_sdl2)
endif()

if(UWD_BUILD_EXAMPLES)
  add_library(uwd_demo STATIC examples/controls_demo.cpp examples/demo.cpp)
  uwd_configure(uwd_demo)
  target_include_directories(uwd_demo PUBLIC examples)
  target_link_libraries(uwd_demo PUBLIC uwd::core)
  set(uwd_tools snapshot)
  if(NOT UWD_SANITIZE) # The benchmark counts allocations in place of the sanitizers.
    list(APPEND uwd_tools benchmark)
  endif()
  foreach(name IN LISTS uwd_tools)
    add_executable(${name} examples/${name}.cpp)
    uwd_configure(${name})
    target_link_libraries(${name} PRIVATE uwd_demo)
  endforeach()
  if(UWD_BUILD_VULKAN AND UWD_BUILD_SDL2)
    if(ANDROID) # See examples/android.
      add_library(showcase SHARED examples/showcase.cpp)
      set_target_properties(showcase PROPERTIES OUTPUT_NAME main)
    else()
      add_executable(showcase examples/showcase.cpp)
    endif()
    uwd_configure(showcase)
    target_link_libraries(showcase PRIVATE uwd_demo uwd::vulkan uwd::sdl2)
    if(TARGET SDL2::SDL2main)
      target_link_libraries(showcase PRIVATE SDL2::SDL2main)
    endif()
  endif()
endif()

if(UWD_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()

if(UWD_INSTALL)
  include(CMakePackageConfigHelpers)
  set(uwd_config_dir "${CMAKE_INSTALL_LIBDIR}/cmake/uwd")
  install(TARGETS ${uwd_libraries} EXPORT uwdTargets)
  install(DIRECTORY include/uwd TYPE INCLUDE)
  install(FILES LICENSE third_party/montserrat/OFL.txt TYPE DOC)
  install(FILES third_party/openbridge/Apache-2.0.txt third_party/openbridge/OpenBridge.txt TYPE DOC)
  install(FILES third_party/noto/OFL.txt TYPE DOC RENAME OFL-Noto.txt)
  install(EXPORT uwdTargets NAMESPACE uwd:: DESTINATION "${uwd_config_dir}")
  configure_package_config_file(cmake/uwdConfig.cmake.in uwdConfig.cmake INSTALL_DESTINATION "${uwd_config_dir}")
  write_basic_package_version_file(uwdConfigVersion.cmake COMPATIBILITY SameMinorVersion)
  install(FILES "${CMAKE_CURRENT_BINARY_DIR}/uwdConfig.cmake" "${CMAKE_CURRENT_BINARY_DIR}/uwdConfigVersion.cmake"
          DESTINATION "${uwd_config_dir}")
endif()
