# burnoutparadise - ReXGlue Recompiled Project
#
# SDK boilerplate lives in generated/rexglue.cmake.

cmake_minimum_required(VERSION 3.25)
project(burnoutparadise LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Codegen needs the disc (game/DEFAULT.XEX). A tree without it (generated/ copied from a checkout that has it, e.g. a
# Linux build) builds that code as it is: generated/rexglue.cmake (rewritten by every codegen run) is included with
# its codegen step turned into a stamp and without its depfile (written with the other checkout's paths).
# BURNOUTPARADISE_CODEGEN=ON or OFF forces either; AUTO picks ON when game/DEFAULT.XEX exists or nothing was generated.
set(BURNOUTPARADISE_CODEGEN "AUTO" CACHE STRING "Run codegen in the build: ON, OFF or AUTO (when game/DEFAULT.XEX exists)")
set_property(CACHE BURNOUTPARADISE_CODEGEN PROPERTY STRINGS AUTO ON OFF)
set(_burnout_codegen ${BURNOUTPARADISE_CODEGEN})
if(_burnout_codegen STREQUAL "AUTO")
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/game/DEFAULT.XEX"
     OR NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/generated/default/sources.cmake")
    set(_burnout_codegen ON)
  else()
    set(_burnout_codegen OFF)
  endif()
endif()
if(_burnout_codegen)
  include(generated/rexglue.cmake)
else()
  file(READ "${CMAKE_CURRENT_SOURCE_DIR}/generated/rexglue.cmake" _burnout_rexglue)
  set(_burnout_codegen_command
    "COMMAND $<TARGET_FILE:rex::rexglue> codegen \${CMAKE_CURRENT_SOURCE_DIR}/burnoutparadise_manifest.toml")
  set(_burnout_codegen_depfile "DEPFILE \"\${CMAKE_CURRENT_SOURCE_DIR}/generated/default/codegen.d\"")
  string(FIND "${_burnout_rexglue}" "${_burnout_codegen_command}" _burnout_at_command)
  string(FIND "${_burnout_rexglue}" "${_burnout_codegen_depfile}" _burnout_at_depfile)
  if(_burnout_at_command EQUAL -1 OR _burnout_at_depfile EQUAL -1)
    message(FATAL_ERROR "generated/rexglue.cmake: its codegen step is not the expected one; regenerate on the disc's checkout")
  endif()
  string(REPLACE "${_burnout_codegen_command}"
    "COMMAND \${CMAKE_COMMAND} -E touch \"\${CMAKE_CURRENT_SOURCE_DIR}/generated/default/codegen.build.stamp\""
    _burnout_rexglue "${_burnout_rexglue}")
  string(REPLACE "${_burnout_codegen_depfile}" "" _burnout_rexglue "${_burnout_rexglue}")
  file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/rexglue_without_codegen.cmake" "${_burnout_rexglue}")
  message(STATUS "Codegen skipped (BURNOUTPARADISE_CODEGEN=${BURNOUTPARADISE_CODEGEN}): the generated code is built as it is")
  include("${CMAKE_CURRENT_BINARY_DIR}/rexglue_without_codegen.cmake")
endif()

# Sources
set(BURNOUTPARADISE_SOURCES
    src/main.cpp
    src/any360_graphics.cpp
    src/any360_system.cpp
    src/xdk_natives.cpp
)

if(WIN32)
    add_executable(burnoutparadise WIN32 ${BURNOUTPARADISE_SOURCES})
else()
    add_executable(burnoutparadise ${BURNOUTPARADISE_SOURCES})
endif()

rexglue_setup_target(burnoutparadise)

# Any360 (github.com/GaetanVigner/Any360): its layers built from its checkout with this toolchain; the GPU goes
# through them with --any360_gpu=true (src/any360_graphics.cpp), the system calls with --any360_sys_groups=...
# (src/any360_system.cpp).
set(BURNOUTPARADISE_ANY360_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../Any360" CACHE PATH "Any360 checkout")
add_subdirectory("${BURNOUTPARADISE_ANY360_DIR}/layer/sys" any360 EXCLUDE_FROM_ALL)
target_link_libraries(burnoutparadise PRIVATE any360_host_rexglue)
# BURNOUTUPDATE.XEX (the game, a title DLL; its target comes from generated/rexglue.cmake) calls the system as the
# executable does: its imports forward to the executable's overrides.
any360_bind_module_targets(burnoutparadise)
# The C runtime functions Any360 has natives for, bound at build time. Neither module has fibers (tools/xapi_fibers.py
# finds none), so no any360_bind_xapi_fibers.
# Left out until proven on this title's code (Any360 docs/NATIVES_TRACKING.md): memmove, strstr and strncmp, which no
# run reaches in the launcher.
any360_bind_xdk_crt(burnoutparadise "${CMAKE_CURRENT_SOURCE_DIR}/generated/default" 8278EDE0 8278EC08 8278ED90)
# The update module's D3D GPU wait step, bound to Any360's native.
any360_bind_d3d_gpu_wait(burnoutparadise_BURNOUTUPDATE "${CMAKE_CURRENT_SOURCE_DIR}/generated/burnoutupdate" MODULE)
# The update module's C runtime functions and D3D textures on Any360's natives (natives in guest DLL modules).
any360_bind_xdk_crt(burnoutparadise_BURNOUTUPDATE "${CMAKE_CURRENT_SOURCE_DIR}/generated/burnoutupdate" MODULE)
any360_bind_d3d_textures(burnoutparadise_BURNOUTUPDATE "${CMAKE_CURRENT_SOURCE_DIR}/generated/burnoutupdate" MODULE)
# The update module's D3D device layout (d3d_layout.h), written by the build from Any360's titles/burnoutparadise.
any360_d3d_layout(burnoutparadise_BURNOUTUPDATE burnoutparadise "${CMAKE_CURRENT_SOURCE_DIR}/generated/burnoutupdate")
# The update module's other XDK library functions.
target_sources(burnoutparadise_BURNOUTUPDATE PRIVATE src/burnoutupdate_xdk_natives.cpp)
set_source_files_properties(src/burnoutupdate_xdk_natives.cpp TARGET_DIRECTORY burnoutparadise_BURNOUTUPDATE
                            PROPERTIES SKIP_PRECOMPILE_HEADERS ON)

# -DBURNOUTPARADISE_ASAN=ON: AddressSanitizer over Any360's layers and this glue (not the recompiled title), to catch heap
# corruption where it happens.
option(BURNOUTPARADISE_ASAN "AddressSanitizer over Any360 and the glue" OFF)
if(BURNOUTPARADISE_ASAN)
  foreach(_asan_target burnoutparadise any360_gfx any360_gfx_vulkan any360_host_rexglue any360_sys any360_sys_ppc any360_xenos_shader)
    if(TARGET ${_asan_target})
      target_compile_options(${_asan_target} PRIVATE -fsanitize=address)
      # Mixed with uninstrumented objects (the title, the runtime): no STL container annotations.
      target_compile_definitions(${_asan_target} PRIVATE _DISABLE_STL_ANNOTATION _DISABLE_STRING_ANNOTATION _DISABLE_VECTOR_ANNOTATION)
    endif()
  endforeach()
  # ASan's runtime defines the global operator new / delete: Any360's allocation counter leaves its own out.
  target_compile_definitions(any360_alloc_meter PRIVATE ANY360_ALLOC_METER_NO_OPERATORS)
  target_link_options(burnoutparadise PRIVATE -fsanitize=address)
endif()

# Line tables for Any360's code and a PDB for the executable (the recompiled title's line tables come from
# REXGLUE_RECOMP_DEBUG_INFO): profiles (any360_gpu_profile) symbolized with llvm-symbolizer.
foreach(_any360_target any360_gfx any360_gfx_vulkan any360_host_rexglue any360_sys any360_xenos_shader)
  if(TARGET ${_any360_target})
    # CodeView and the PDB are the Windows (COFF) link's; line tables everywhere.
    target_compile_options(${_any360_target} PRIVATE -gline-tables-only $<$<PLATFORM_ID:Windows>:-gcodeview>)
  endif()
endforeach()
if(WIN32)
  target_link_options(burnoutparadise PRIVATE "-Wl,/DEBUG")
endif()

# The runtime next to the executable (its RUNPATH is $ORIGIN); build.ps1 does it on Windows.
if(NOT WIN32)
  foreach(_rex_lib rex::runtime rex::gpu-xenos)
    if(TARGET ${_rex_lib})
      add_custom_command(TARGET burnoutparadise POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:${_rex_lib}> $<TARGET_FILE_DIR:burnoutparadise>
        VERBATIM)
    endif()
  endforeach()
endif()

# Writes the decrypted, decompressed guest image of default.xex (the input of tools/find-missing-functions.py and of
# Any360's analysis tools): cmake --build <dir> --target burnoutparadise_dump_image
add_executable(burnoutparadise_dump_image EXCLUDE_FROM_ALL tools/dump_image/main.cpp)
target_link_libraries(burnoutparadise_dump_image PRIVATE rex::runtime)
if(WIN32)
  add_custom_command(TARGET burnoutparadise_dump_image POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_FILE:rex::runtime>" "$<TARGET_FILE_DIR:burnoutparadise_dump_image>"
      VERBATIM)
endif()
