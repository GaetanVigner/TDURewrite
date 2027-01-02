# tdu - ReXGlue Recompiled Project
#
# SDK boilerplate lives in generated/rexglue.cmake.

cmake_minimum_required(VERSION 3.25)
project(tdu LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(generated/rexglue.cmake)

# Sources
set(TDU_SOURCES
    src/main.cpp
    src/any360_graphics.cpp
    src/any360_system.cpp
    src/video_pacing.cpp
    src/ultrawide.cpp
    src/video_shape.cpp
    src/map_width.cpp
    src/xdk_natives.cpp
)

if(WIN32)
    add_executable(tdu WIN32 ${TDU_SOURCES})
else()
    add_executable(tdu ${TDU_SOURCES})
endif()

rexglue_setup_target(tdu)

# Any360 (github.com/GaetanVigner/Any360): its layers built from its checkout with this toolchain; the GPU goes
# through them with --any360_gpu=true (src/any360_graphics.cpp), the system calls with --any360_sys_groups=...
# (src/any360_system.cpp).
set(TDU_ANY360_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../Any360" CACHE PATH "Any360 checkout")
if(NOT EXISTS "${TDU_ANY360_DIR}/layer/gfx/include/any360/gfx/vulkan/fill_window.h")
  message(FATAL_ERROR "Apply patches/renderer.patch to ${TDU_ANY360_DIR} first (docs/ULTRAWIDE.md)")
endif()
add_subdirectory("${TDU_ANY360_DIR}/layer/sys" any360 EXCLUDE_FROM_ALL)
target_link_libraries(tdu PRIVATE any360_host_rexglue)
# The C runtime functions Any360 has natives for, found in the generated code by their instructions and bound at build
# time (tools/xdk_crt.py); those src/xdk_natives.cpp binds by hand are left out.
any360_bind_xdk_crt(tdu "${TDU_GENERATED_DIR}")
# The D3D runtime's layout (src/xdk_natives.cpp's d3d_layout.h), made at build time from Any360's titles/tdu/d3d_layout.json.
any360_d3d_layout(tdu tdu "${CMAKE_CURRENT_SOURCE_DIR}/generated/default")

# -DTDU_ASAN=ON: AddressSanitizer over Any360's layers and this glue (not the recompiled title), to catch heap
# corruption where it happens.
option(TDU_ASAN "AddressSanitizer over Any360 and the glue" OFF)
if(TDU_ASAN)
  foreach(_asan_target tdu any360_gfx any360_gfx_vulkan any360_host_rexglue any360_sys any360_sys_ppc any360_xenos_shader)
    if(TARGET ${_asan_target})
      target_compile_options(${_asan_target} PRIVATE -fsanitize=address)
      # Mixed with uninstrumented objects (the title, the runtime): no STL container annotations.
      target_compile_definitions(${_asan_target} PRIVATE _DISABLE_STL_ANNOTATION _DISABLE_STRING_ANNOTATION _DISABLE_VECTOR_ANNOTATION)
    endif()
  endforeach()
  target_link_options(tdu PRIVATE -fsanitize=address)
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
  target_link_options(tdu PRIVATE "-Wl,/DEBUG")
endif()

# The runtime next to the executable (its RUNPATH is $ORIGIN); build.ps1 does it on Windows.
if(NOT WIN32)
  foreach(_rex_lib rex::runtime rex::gpu-xenos)
    if(TARGET ${_rex_lib})
      add_custom_command(TARGET tdu POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:${_rex_lib}> $<TARGET_FILE_DIR:tdu>
        VERBATIM)
    endif()
  endforeach()
endif()

# ctest: the codegen step (cmake/tdu_codegen.cmake) keeps unchanged files' times, never writes the source tree's
# manifest, and names the real inputs in its depfile (tests/codegen/codegen_test.cmake, with a stand-in generator).
enable_testing()
add_test(NAME tdu_codegen_incremental
         COMMAND ${CMAKE_COMMAND} "-DSOURCE_ROOT=${CMAKE_CURRENT_SOURCE_DIR}" "-DWORK=${CMAKE_BINARY_DIR}/codegen-test"
                 -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/codegen/codegen_test.cmake")

# The decrypted, decompressed guest image of default.xex, loaded the way codegen loads it (for Any360's analysis
# tools and the Ghidra import): cmake --build <dir> --target tdu_dump_image
add_executable(tdu_dump_image EXCLUDE_FROM_ALL tools/dump_image/main.cpp)
target_link_libraries(tdu_dump_image PRIVATE rex::runtime)
if(WIN32)
  add_custom_command(TARGET tdu_dump_image POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_FILE:rex::runtime>" "$<TARGET_FILE_DIR:tdu_dump_image>"
      VERBATIM)
endif()
