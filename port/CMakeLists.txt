# Native port (ADR 0010): CMake and Clang, separate from the matching build.
cmake_minimum_required(VERSION 3.20)
# The port is a 32-bit program, so Game code's pointers are 4 bytes (ADR 0022).
if(CMAKE_HOST_WIN32 AND NOT CMAKE_C_COMPILER_TARGET)
  set(CMAKE_C_COMPILER_TARGET i686-pc-windows-msvc)
  set(CMAKE_CXX_COMPILER_TARGET i686-pc-windows-msvc) # SDL has C++ files
  set(CMAKE_ASM_COMPILER_TARGET i686-pc-windows-msvc)
elseif(CMAKE_HOST_UNIX AND NOT CMAKE_HOST_APPLE)
  set(CMAKE_C_FLAGS_INIT -m32)
  set(CMAKE_CXX_FLAGS_INIT -m32)
  set(CMAKE_ASM_FLAGS_INIT -m32)
endif()

project(sotc_port LANGUAGES C)
if(NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
  message(FATAL_ERROR "The Native port is 32-bit (ADR 0022). Delete the build folder if it was configured for 64-bit.")
endif()

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

if(NOT CMAKE_C_COMPILER_ID MATCHES "Clang")
  message(WARNING "The Native port is built with Clang (clang-cl on Windows); ${CMAKE_C_COMPILER_ID} is untested.")
endif()

option(SOTC_PORT_WERROR "Treat warnings as errors" OFF)
option(SOTC_PORT_SANITIZE "Build with AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
option(SOTC_PORT_SDL "Build the SDL3 window and input layer (finds SDL3, or fetches it)" OFF)

if(MSVC)
  set(SOTC_PORT_WARNINGS /W4)
  if(SOTC_PORT_WERROR)
    list(APPEND SOTC_PORT_WARNINGS /WX)
  endif()
else()
  set(SOTC_PORT_WARNINGS -Wall -Wextra -Wpedantic -Wshadow -Wstrict-prototypes)
  if(SOTC_PORT_WERROR)
    list(APPEND SOTC_PORT_WARNINGS -Werror)
  endif()
endif()

if(WIN32)
  # The CRT's portable function names (fopen and the rest) are fine here,
  # with clang-cl or with the GNU-style clang driver.
  add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
endif()

if(SOTC_PORT_SANITIZE)
  add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=all)
  add_link_options(-fsanitize=address,undefined)
endif()

# Disc image reader and NICO.DAT parser.
add_library(sotc_disc STATIC disc/disc_image.c disc/nicodat.c)
target_include_directories(sotc_disc PUBLIC disc)
target_compile_options(sotc_disc PRIVATE ${SOTC_PORT_WARNINGS})

# Prints the NICO.DAT table of contents of a Disc image.
add_executable(nicoinfo tools/nicoinfo.c)
target_link_libraries(nicoinfo PRIVATE sotc_disc)
target_compile_options(nicoinfo PRIVATE ${SOTC_PORT_WARNINGS})

# Render translator (ADR 0007): GS dumps, GS memory, GIF translation and the CPU reference backend.
# gs_gpu_map.c is the SDL-free half of the SDL_GPU backend (state mapping, vertex layout).
add_library(sotc_render STATIC render/gs_vram.c render/gsdump.c render/gs_translate.c render/gs_ref.c
  render/gs_gpu_map.c)
target_include_directories(sotc_render PUBLIC render)
target_compile_options(sotc_render PRIVATE ${SOTC_PORT_WARNINGS})
# The CPU rasterizer is far too slow unoptimized, even in a debug build.
if(NOT SOTC_PORT_SANITIZE)
  target_compile_options(sotc_render PRIVATE $<IF:$<BOOL:${MSVC}>,/clang:-O2,-O2>)
endif()
if(UNIX)
  target_link_libraries(sotc_render PUBLIC m)
endif()

# VU1 (docs/vu1-microprograms.md): the reference interpreter and the loader for
# the owner's microcode, test oracles for the C translations of the
# microprograms. No FMA contraction, so C and interpreter round alike.
add_library(sotc_vu1 STATIC render/vu1.c render/vu1_mc.c render/vu1_mc_common.c render/vu1_mc_solid.c render/vu1_mc_skin.c render/vu1_mc_mesh.c
            render/vu1_mc_particle.c render/vu1_mc_solid_dissolve.c
            render/vu1_mc_solid_pointlight.c render/vu1_mc_solid_water.c render/vu1_mc_shadow_volume.c render/vu1_mc_line.c)
target_include_directories(sotc_vu1 PUBLIC render)
target_compile_options(sotc_vu1 PRIVATE ${SOTC_PORT_WARNINGS} $<IF:$<BOOL:${MSVC}>,/clang:-ffp-contract=off,-ffp-contract=off>)
# The interpreter runs most of what is drawn: far too slow unoptimized.
if(NOT SOTC_PORT_SANITIZE)
  target_compile_options(sotc_vu1 PRIVATE $<IF:$<BOOL:${MSVC}>,/clang:-O2,-O2>)
endif()
if(UNIX)
  target_link_libraries(sotc_vu1 PUBLIC m)
endif()

# Disassembles a microprogram set from the owner's MANAGER.XFF (local use only).
add_executable(vu1dis tools/vu1dis.c)
target_link_libraries(vu1dis PRIVATE sotc_vu1)
target_compile_options(vu1dis PRIVATE ${SOTC_PORT_WARNINGS})

# Draws a frame of a PCSX2 GS dump to a PNG.
add_executable(gsframe tools/gsframe.c)
target_link_libraries(gsframe PRIVATE sotc_render)
target_compile_options(gsframe PRIVATE ${SOTC_PORT_WARNINGS})

# Sound driver (docs/sound-driver.md). The R3000 interpreter, IRX loader and
# sg2_ref (the original driver on the interpreter) are its test oracle.
add_library(sotc_sound STATIC sound/sg2drv.c sound/spu2.c sound/sd_spu2.c sound/iop_cpu.c sound/irx.c sound/sg2_ref.c)
target_include_directories(sotc_sound PUBLIC sound)
target_compile_options(sotc_sound PRIVATE ${SOTC_PORT_WARNINGS})

# Runtime core: game memory (ADR 0022) and EE threads as fibers (ADR 0014).
add_library(sotc_runtime STATIC runtime/fiber.c runtime/ee_kernel.c runtime/lowmem.c
  runtime/module_data.c runtime/port_stub.c runtime/ps2_call.c)
target_include_directories(sotc_runtime PUBLIC runtime)
target_compile_options(sotc_runtime PRIVATE ${SOTC_PORT_WARNINGS})

# Game code's VU0 helpers (include/vu0.h) in C. No FMA contraction: VU0's
# vmadd rounds the product and the sum separately.
add_library(sotc_vu0 STATIC vu0/vu0.c)
target_include_directories(sotc_vu0 PUBLIC vu0 "${PROJECT_SOURCE_DIR}/../include")
target_compile_definitions(sotc_vu0 PUBLIC TARGET_PC)
target_compile_options(sotc_vu0 PRIVATE ${SOTC_PORT_WARNINGS} $<IF:$<BOOL:${MSVC}>,/clang:-ffp-contract=off,-ffp-contract=off>)
if(UNIX)
  target_link_libraries(sotc_vu0 PUBLIC m)
endif()

# Links a program at a low, fixed base, so runtime/lowmem.h works: RAM sits
# inside the image at its PS2 addresses. Large address awareness stays off (the
# 32-bit default), so every address is below 2 GB.
function(sotc_low_memory target)
  if(WIN32)
    target_link_options(${target} PRIVATE "LINKER:/BASE:0x400000" "LINKER:/DYNAMICBASE:NO")
  else()
    # GNU ld puts a 32-bit program at 0x08048000, above PS2 RAM.
    target_link_options(${target} PRIVATE -no-pie "LINKER:-Ttext-segment=0x400000")
  endif()
endfunction()

# SDK adapters (docs/sdk-adapters.md): the Platform layer's stand-ins for the
# SDK routines Game code calls.
add_library(sotc_sdk STATIC sdk/sdk_alloc.c sdk/sdk_iop.c sdk/sdk_cdvd.c sdk/sdk_fileio.c sdk/sdk_sif.c sdk/sdk_sg2.c
  sdk/sdk_kernel.c sdk/sdk_pad.c sdk/sdk_graph.c sdk/sdk_dma.c sdk/sdk_vif.c sdk/sdk_hostfs.c
  sdk/sdk_mc2.c)
target_include_directories(sotc_sdk PUBLIC sdk)
target_link_libraries(sotc_sdk PUBLIC sotc_disc sotc_runtime sotc_sound sotc_platform sotc_render sotc_vu1)
target_compile_options(sotc_sdk PRIVATE ${SOTC_PORT_WARNINGS})

# Pad mapping from host gamepads and keyboards (ADR 0009); no SDL needed.
add_library(sotc_platform STATIC platform/pad.c)
target_include_directories(sotc_platform PUBLIC platform)
target_compile_options(sotc_platform PRIVATE ${SOTC_PORT_WARNINGS})

# The port's own libraries are on every frame's path: optimized, as the
# renderer and VU1 are.
function(sotc_optimize)
  if(NOT SOTC_PORT_SANITIZE)
    foreach(lib ${ARGN})
      # no errno from math: sqrtf stays an instruction (test_kernel_port links no CRT)
      target_compile_options(${lib} PRIVATE $<IF:$<BOOL:${MSVC}>,/clang:-O2,-O2> $<IF:$<BOOL:${MSVC}>,/clang:-fno-math-errno,-fno-math-errno>)
    endforeach()
  endif()
endfunction()
sotc_optimize(sotc_sdk sotc_vu0 sotc_runtime sotc_disc sotc_sound sotc_platform)

# SDL3 window, frame loop and input (ADR 0009). Off by default so the
# port builds offline and CI's tests need no SDL; see CLAUDE.md.
if(SOTC_PORT_SDL)
  find_package(SDL3 CONFIG QUIET)
  if(NOT SDL3_FOUND)
    message(STATUS "SDL3 not found: fetching release-3.4.22")
    include(FetchContent)
    set(SDL_SHARED OFF CACHE BOOL "" FORCE)
    set(SDL_STATIC ON CACHE BOOL "" FORCE)
    set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
    set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(SDL3
      GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
      GIT_TAG release-3.4.22 # 4efb4a0d95e8187a77f2574d197e6843e483c5bf
      GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(SDL3)
  endif()

  add_library(sotc_platform_sdl STATIC platform/sdl_platform.c platform/sdl_gs_thread.c)
  target_link_libraries(sotc_platform_sdl PUBLIC sotc_platform sotc_render SDL3::SDL3)
  target_compile_options(sotc_platform_sdl PRIVATE ${SOTC_PORT_WARNINGS})

  # Opens the window and prints the pad state, to check the mapping by hand.
  add_executable(padview tools/padview.c)
  target_link_libraries(padview PRIVATE sotc_platform_sdl)
  target_compile_options(padview PRIVATE ${SOTC_PORT_WARNINGS})

  # SDL_GPU backend for the Render translator's draw batches. Its shaders are
  # precompiled into render/gs_gpu_shaders.h (render/shaders/compile_shaders.py).
  add_library(sotc_render_gpu STATIC render/gs_gpu.c)
  target_link_libraries(sotc_render_gpu PUBLIC sotc_render SDL3::SDL3)
  target_compile_options(sotc_render_gpu PRIVATE ${SOTC_PORT_WARNINGS})
  if(NOT SOTC_PORT_SANITIZE) # as sotc_render
    target_compile_options(sotc_render_gpu PRIVATE $<IF:$<BOOL:${MSVC}>,/clang:-O2,-O2>)
  endif()

  # SDL3 audio output for the SPU2 model, and a tool that plays notes
  # through the whole Sound chain to check it by ear.
  add_library(sotc_sound_sdl STATIC sound/sound_out.c sdk/sdk_sg2_sdl.c)
  target_link_libraries(sotc_sound_sdl PUBLIC sotc_sound sotc_sdk SDL3::SDL3)
  target_compile_options(sotc_sound_sdl PRIVATE ${SOTC_PORT_WARNINGS})
  add_executable(soundcheck tools/soundcheck.c)
  target_link_libraries(soundcheck PRIVATE sotc_sound_sdl)
  target_compile_options(soundcheck PRIVATE ${SOTC_PORT_WARNINGS})
  if(NOT MSVC AND NOT WIN32)
    target_link_libraries(soundcheck PRIVATE m)
  endif()

  # gsframe --gpu draws the dump through the GPU backend too.
  target_compile_definitions(gsframe PRIVATE SOTC_GSFRAME_GPU)
  target_link_libraries(gsframe PRIVATE sotc_render_gpu)
endif()

# All Game code, compiled for the port. Much of it doesn't compile yet, so it
# isn't part of the default build; tools/port_compile.py counts what does.
file(GLOB SOTC_GAME_SOURCES CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/../src/xff/*/*.c")
add_library(sotc_game OBJECT EXCLUDE_FROM_ALL ${SOTC_GAME_SOURCES})
target_compile_definitions(sotc_game PRIVATE TARGET_PC)
target_include_directories(sotc_game PRIVATE "${PROJECT_SOURCE_DIR}/../include" sdk runtime)
# VU0: the helpers of include/vu0.h, and port/vu0/vu0_regs.h for a file's own asm.
target_link_libraries(sotc_game PRIVATE sotc_vu0)
# The C dialect gcc 2.96 took. Warnings are off: pointer and int conversions
# are what the low address space is for (ADR 0020). An implicit declaration
# stays an error, since a float result would be read as an int.
set_target_properties(sotc_game PROPERTIES C_STANDARD 90 C_EXTENSIONS ON)
target_compile_options(sotc_game PRIVATE -Wno-everything -Werror=implicit-function-declaration
  -fno-strict-aliasing -ffp-contract=off)
if(WIN32)
  # Lay structures out as the PS2's gcc did: a char after bit-fields shares their
  # word. Clang can only do that for the GNU Windows target, whose calling
  # convention is the same.
  target_compile_options(sotc_game PRIVATE --target=i686-pc-windows-gnu -mno-ms-bitfields -fms-extensions -gcodeview
    # Stops at a function that overwrites its frame, which the PS2 ABI or the
    # original compiler's stack layout let pass (port/game/loader.c).
    -fstack-protector-all)
endif()

# The port itself: all Game code linked whole, with stubs for what's missing and
# the modules' data bound (tools/port_link.py). Needs the owner's XFFs in iso/;
# build it with `cmake --build <dir> --target sotc`, run it with the Disc image.
set(SOTC_ISO "${PROJECT_SOURCE_DIR}/../iso")
if(WIN32 AND EXISTS "${SOTC_ISO}/GAMECORE.XFF" AND EXISTS "${SOTC_ISO}/KERNEL.XFF" AND EXISTS "${SOTC_ISO}/MANAGER.XFF")
  enable_language(ASM)
  find_package(Python3 REQUIRED COMPONENTS Interpreter)
  find_program(SOTC_LLVM_NM llvm-nm HINTS "C:/Program Files/LLVM/bin" REQUIRED)
  file(GLOB SOTC_LINKED_SOURCES CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/../src/xff/KERNEL/*.c"
    "${PROJECT_SOURCE_DIR}/../src/xff/MANAGER/*.c" "${PROJECT_SOURCE_DIR}/../src/xff/GAMECORE/*.c")
  add_library(sotc_linked_game OBJECT EXCLUDE_FROM_ALL ${SOTC_LINKED_SOURCES})
  target_compile_definitions(sotc_linked_game PRIVATE TARGET_PC)
  target_include_directories(sotc_linked_game PRIVATE "${PROJECT_SOURCE_DIR}/../include" vu0 sdk runtime)
  set_target_properties(sotc_linked_game PROPERTIES C_STANDARD 90 C_EXTENSIONS ON)
  target_compile_options(sotc_linked_game PRIVATE $<TARGET_PROPERTY:sotc_game,COMPILE_OPTIONS>
    -g -Dqsort=game_qsort -Datanf=game_atanf -Dsinf=game_sinf -Dsqrtf=__builtin_sqrtf) # the CRT has its own, which the adapters use; no sqrtf to link
  # Optimized, keeping what matched code relies on that C leaves undefined.
  if(NOT SOTC_PORT_SANITIZE)
    target_compile_options(sotc_linked_game PRIVATE -O2 -fwrapv -fno-delete-null-pointer-checks
      -fno-builtin -fno-strict-aliasing -fno-strict-float-cast-overflow -ftrivial-auto-var-init=zero
      -fno-math-errno) # VU0's square roots stay instructions: x86 has no sqrtf to call
    set_property(TARGET sotc_linked_game PROPERTY C_COMPILER_LAUNCHER
      "${Python3_EXECUTABLE}" "${PROJECT_SOURCE_DIR}/../tools/keep_statics.py")
  endif()
  # Keep statics that only the data points at, for tools/port_link.py. Not in
  # files with system headers, whose inline functions would be emitted too.
  foreach(source ${SOTC_LINKED_SOURCES})
    file(STRINGS "${source}" system_includes REGEX "^#include <")
    if(NOT system_includes)
      set_property(SOURCE "${source}" APPEND PROPERTY COMPILE_OPTIONS -Xclang -femit-all-decls)
    endif()
  endforeach()

  set(SOTC_LINK_DIR "${CMAKE_CURRENT_BINARY_DIR}/game_link")
  set(SOTC_LINK_GENERATED "${SOTC_LINK_DIR}/stubs.c" "${SOTC_LINK_DIR}/imports.s")
  foreach(module KERNEL MANAGER GAMECORE)
    list(APPEND SOTC_LINK_GENERATED "${SOTC_LINK_DIR}/${module}_data.s" "${SOTC_LINK_DIR}/${module}_map.c")
  endforeach()
  add_library(sotc_loader STATIC EXCLUDE_FROM_ALL game/loader.c game/subthread.c game/handwritten.c game/ctype.c)
  target_link_libraries(sotc_loader PRIVATE sotc_sdk)
  target_compile_options(sotc_loader PRIVATE ${SOTC_PORT_WARNINGS})
  # The Loader's matched C that Game code calls: relocating the XFF data files
  # and reading the pads.
  set(SOTC_LOADER_C_SOURCES)
  foreach(name RelocateElfInfoHeader DecodeSection ResolveRelocation RelocateCode RelocateSelfSymbol
      DisposeRelocationElement FreeDecodedSection LoaderSysRelocateOnlineElfInfo
      padsysInit padSysTickProc padSysGet padSysVibSetAcrParam)
    list(APPEND SOTC_LOADER_C_SOURCES "${PROJECT_SOURCE_DIR}/../src/loader/${name}.c")
  endforeach()
  add_library(sotc_loader_c STATIC EXCLUDE_FROM_ALL ${SOTC_LOADER_C_SOURCES})
  set_target_properties(sotc_loader_c PROPERTIES C_STANDARD 90 C_EXTENSIONS ON)
  target_compile_definitions(sotc_loader_c PRIVATE TARGET_PC)
  target_include_directories(sotc_loader_c PRIVATE "${PROJECT_SOURCE_DIR}/../include")
  # Unoptimized in every build type: nothing here is on a frame's path.
  target_compile_options(sotc_loader_c PRIVATE $<TARGET_PROPERTY:sotc_game,COMPILE_OPTIONS> -O0)
  foreach(lib sotc_loader sotc_loader_c)
    target_compile_options(${lib} PRIVATE -include "${CMAKE_CURRENT_SOURCE_DIR}/game/loader_names.h")
  endforeach()
  sotc_optimize(sotc_loader)
  set(SOTC_LINK_LIBS sotc_loader_c sotc_loader sotc_sdk sotc_vu0 sotc_disc sotc_runtime sotc_sound sotc_render sotc_platform sotc_vu1)
  set(SOTC_LINK_INPUTS "$<TARGET_OBJECTS:sotc_linked_game>")
  foreach(lib ${SOTC_LINK_LIBS})
    list(APPEND SOTC_LINK_INPUTS "$<TARGET_FILE:${lib}>")
  endforeach()
  file(GENERATE OUTPUT "${SOTC_LINK_DIR}/inputs.txt" CONTENT "${SOTC_LINK_INPUTS}")
  add_custom_command(OUTPUT ${SOTC_LINK_GENERATED}
    COMMAND Python3::Interpreter "${PROJECT_SOURCE_DIR}/../tools/port_link.py" --nm "${SOTC_LLVM_NM}"
      --xff "${SOTC_ISO}" --out "${SOTC_LINK_DIR}" --symbol-prefix=_ "${SOTC_LINK_DIR}/inputs.txt"
    DEPENDS ${SOTC_LINK_INPUTS} "${PROJECT_SOURCE_DIR}/../tools/port_link.py"
      "${PROJECT_SOURCE_DIR}/../tools/module_data.py"
    COMMAND_EXPAND_LISTS VERBATIM)
  add_executable(sotc EXCLUDE_FROM_ALL game/main.c game/drive.c ${SOTC_LINK_GENERATED}
    $<TARGET_OBJECTS:sotc_linked_game>)
  # Game code declares sprintf and vsprintf itself; the CRT only has them inline.
  target_link_libraries(sotc PRIVATE ${SOTC_LINK_LIBS} legacy_stdio_definitions)
  if(SOTC_PORT_SDL)
    target_link_libraries(sotc PRIVATE sotc_platform_sdl sotc_sound_sdl sotc_render_gpu)
    target_compile_definitions(sotc PRIVATE SOTC_PORT_SDL)
    # The game has its own libm, and SDL's objects repeat the CRT's inline
    # float functions: keep the game's, which come first.
    target_link_options(sotc PRIVATE "LINKER:/FORCE:MULTIPLE")
  endif()
  # The stubs declare every function as void(void).
  set_source_files_properties("${SOTC_LINK_DIR}/stubs.c" PROPERTIES COMPILE_OPTIONS -w)
  # The GNU-target Game code probes large frames with mingw's name for __chkstk.
  target_link_options(sotc PRIVATE -g "LINKER:/FIXED:NO" "LINKER:/alternatename:__alloca=__chkstk") # keep the relocations: they name the import sites
  sotc_low_memory(sotc)
endif()

include(CTest)
if(BUILD_TESTING)
  add_library(sotc_synthetic STATIC tests/synthetic.c)
  target_include_directories(sotc_synthetic PUBLIC tests)
  target_compile_options(sotc_synthetic PRIVATE ${SOTC_PORT_WARNINGS})

  foreach(test test_disc_image test_nicodat)
    add_executable(${test} tests/${test}.c)
    target_link_libraries(${test} PRIVATE sotc_disc sotc_synthetic)
    target_compile_options(${test} PRIVATE ${SOTC_PORT_WARNINGS})
    add_test(NAME ${test} COMMAND ${test} WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})
  endforeach()

  foreach(test test_gs_vram test_gsdump test_gs_translate test_gs_ref test_gs_gpu_map)
    add_executable(${test} tests/${test}.c)
    target_link_libraries(${test} PRIVATE sotc_render)
    target_include_directories(${test} PRIVATE tests)
    target_compile_options(${test} PRIVATE ${SOTC_PORT_WARNINGS})
    add_test(NAME ${test} COMMAND ${test} WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})
  endforeach()

  # The VU1 interpreter. Given the owner's MANAGER.XFF (SOTC_PORT_MANAGER_XFF,
  # default iso/MANAGER.XFF), it also checks that every microprogram decodes.
  set(SOTC_PORT_MANAGER_XFF "${PROJECT_SOURCE_DIR}/../iso/MANAGER.XFF" CACHE FILEPATH
      "The owner's MANAGER.XFF, for local-only VU1 microcode tests")
  add_executable(test_vu1 tests/test_vu1.c)
  target_link_libraries(test_vu1 PRIVATE sotc_vu1)
  target_include_directories(test_vu1 PRIVATE tests)
  target_compile_options(test_vu1 PRIVATE ${SOTC_PORT_WARNINGS})
  add_test(NAME test_vu1 COMMAND test_vu1 ${SOTC_PORT_MANAGER_XFF} WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})

  # The microprogram translations: synthetic checks, and locally the
  # comparison with the interpreter running the original microcode.
  foreach(test test_vu1_mc_solid test_vu1_mc_skin test_vu1_mc_mesh test_vu1_mc_particle test_vu1_mc_solid_dissolve
          test_vu1_mc_solid_pointlight test_vu1_mc_solid_water test_vu1_mc_shadow_volume test_vu1_mc_line)
    add_executable(${test} tests/${test}.c)
    target_link_libraries(${test} PRIVATE sotc_vu1)
    target_include_directories(${test} PRIVATE tests)
    target_compile_options(${test} PRIVATE ${SOTC_PORT_WARNINGS} $<IF:$<BOOL:${MSVC}>,/clang:-ffp-contract=off,-ffp-contract=off>)
    add_test(NAME ${test} COMMAND ${test} ${SOTC_PORT_MANAGER_XFF} WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})
  endforeach()

  # The Sound driver's oracle. Given the owner's Disc image (SOTC_PORT_DISC_IMAGE,
  # default the first iso/*.iso), test_sg2_ref also runs the original driver.
  file(GLOB SOTC_PORT_ISO_CANDIDATES "${PROJECT_SOURCE_DIR}/../iso/*.iso")
  set(SOTC_PORT_ISO_DEFAULT "")
  if(SOTC_PORT_ISO_CANDIDATES)
    list(SORT SOTC_PORT_ISO_CANDIDATES)
    list(GET SOTC_PORT_ISO_CANDIDATES 0 SOTC_PORT_ISO_DEFAULT)
  endif()
  set(SOTC_PORT_DISC_IMAGE "${SOTC_PORT_ISO_DEFAULT}" CACHE FILEPATH
      "The owner's Disc image, for local-only Sound driver tests")
  foreach(test test_iop_cpu test_irx test_sg2_ref test_sg2drv test_spu2 test_sd_spu2)
    add_executable(${test} tests/${test}.c)
    target_link_libraries(${test} PRIVATE sotc_sound sotc_disc)
    target_include_directories(${test} PRIVATE tests)
    target_compile_options(${test} PRIVATE ${SOTC_PORT_WARNINGS})
  endforeach()
  add_test(NAME test_iop_cpu COMMAND test_iop_cpu WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})
  add_test(NAME test_irx COMMAND test_irx WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})
  add_test(NAME test_sg2_ref COMMAND test_sg2_ref "${SOTC_PORT_DISC_IMAGE}" WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})
  add_test(NAME test_spu2 COMMAND test_spu2 WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})
  add_test(NAME test_sd_spu2 COMMAND test_sd_spu2 WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})
  add_test(NAME test_sg2drv COMMAND test_sg2drv "${SOTC_PORT_DISC_IMAGE}" WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})

  add_executable(test_ps2_call tests/test_ps2_call.c)
  target_link_libraries(test_ps2_call PRIVATE sotc_runtime)
  target_include_directories(test_ps2_call PRIVATE "${PROJECT_SOURCE_DIR}/../include")
  target_compile_definitions(test_ps2_call PRIVATE TARGET_PC)
  # No ${SOTC_PORT_WARNINGS}: PS2_KINDS uses _Generic on values of any type.
  add_test(NAME test_ps2_call COMMAND test_ps2_call WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})

  foreach(test test_fiber test_ee_kernel)
    add_executable(${test} tests/${test}.c)
    target_link_libraries(${test} PRIVATE sotc_runtime)
    target_include_directories(${test} PRIVATE tests)
    target_compile_options(${test} PRIVATE ${SOTC_PORT_WARNINGS})
    add_test(NAME ${test} COMMAND ${test} WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})
  endforeach()

  add_executable(test_vu0 tests/test_vu0.c)
  target_link_libraries(test_vu0 PRIVATE sotc_vu0)
  target_include_directories(test_vu0 PRIVATE tests)
  target_compile_options(test_vu0 PRIVATE ${SOTC_PORT_WARNINGS})
  add_test(NAME test_vu0 COMMAND test_vu0)

  add_executable(test_ctype tests/test_ctype.c game/ctype.c)
  target_compile_options(test_ctype PRIVATE ${SOTC_PORT_WARNINGS} -UNDEBUG)
  add_test(NAME test_ctype COMMAND test_ctype)

  add_executable(test_handwritten tests/test_handwritten.c game/handwritten.c)
  target_include_directories(test_handwritten PRIVATE tests)
  target_compile_options(test_handwritten PRIVATE ${SOTC_PORT_WARNINGS})
  add_test(NAME test_handwritten COMMAND test_handwritten)

  add_executable(test_vu0_gpr tests/test_vu0_gpr.c)
  target_link_libraries(test_vu0_gpr PRIVATE sotc_vu0)
  target_include_directories(test_vu0_gpr PRIVATE tests)
  target_compile_options(test_vu0_gpr PRIVATE ${SOTC_PORT_WARNINGS})
  add_test(NAME test_vu0_gpr COMMAND test_vu0_gpr)

  # KERNEL's C for its inline asm, run through the Game code's own functions.
  set(kernel "${PROJECT_SOURCE_DIR}/../src/xff/KERNEL")
  add_library(sotc_kernel_under_test STATIC EXCLUDE_FROM_ALL ${kernel}/iosmvec.c ${kernel}/ioscolor.c
    ${kernel}/iosIColScale.c ${kernel}/iossincos.c ${kernel}/iosmath.c ${kernel}/iosvector.c)
  target_include_directories(sotc_kernel_under_test PUBLIC "${PROJECT_SOURCE_DIR}/../include")
  target_link_libraries(sotc_kernel_under_test PUBLIC sotc_vu0 sotc_runtime)
  set_target_properties(sotc_kernel_under_test PROPERTIES C_STANDARD 90 C_EXTENSIONS ON)
  target_compile_options(sotc_kernel_under_test PRIVATE -Wno-everything -fno-strict-aliasing
    -ffp-contract=off -ffunction-sections)
  add_executable(test_kernel_port tests/test_kernel_port.c)
  target_link_libraries(test_kernel_port PRIVATE sotc_kernel_under_test)
  target_include_directories(test_kernel_port PRIVATE tests)
  # Only the functions under test are kept: the rest of these files calls
  # into other modules.
  if(WIN32)
    target_link_options(test_kernel_port PRIVATE "LINKER:/OPT:REF")
  else()
    target_link_options(test_kernel_port PRIVATE "LINKER:--gc-sections")
  endif()
  sotc_low_memory(test_kernel_port)
  add_test(NAME test_kernel_port COMMAND test_kernel_port)

  # Port-only handling of bugs in the Original, in MANAGER files that call into
  # everything: only the functions under test run, the rest stays unresolved.
  set(manager "${PROJECT_SOURCE_DIR}/../src/xff/MANAGER")
  add_executable(test_original_bugs tests/test_original_bugs.c ${manager}/globallight.c ${manager}/collision_db.c)
  target_compile_definitions(test_original_bugs PRIVATE TARGET_PC)
  target_include_directories(test_original_bugs PRIVATE tests "${PROJECT_SOURCE_DIR}/../include" sdk runtime)
  target_link_libraries(test_original_bugs PRIVATE sotc_vu0 sotc_runtime)
  target_compile_options(test_original_bugs PRIVATE -Wno-everything -fno-strict-aliasing -ffp-contract=off
    -ffunction-sections)
  if(WIN32)
    target_link_options(test_original_bugs PRIVATE "LINKER:/OPT:REF" "LINKER:/FORCE:UNRESOLVED")
  else()
    target_link_options(test_original_bugs PRIVATE "LINKER:--gc-sections" "LINKER:--unresolved-symbols=ignore-all")
  endif()
  sotc_low_memory(test_original_bugs)
  add_test(NAME test_original_bugs COMMAND test_original_bugs)

  # The macros Game code takes from include/port.h.
  add_executable(test_port_h tests/test_port_h.c)
  target_include_directories(test_port_h PRIVATE tests "${PROJECT_SOURCE_DIR}/../include")
  target_compile_definitions(test_port_h PRIVATE TARGET_PC)
  sotc_low_memory(test_port_h)
  add_test(NAME test_port_h COMMAND test_port_h)

  add_executable(test_module_data tests/test_module_data.c)
  target_link_libraries(test_module_data PRIVATE sotc_runtime)
  target_include_directories(test_module_data PRIVATE tests)
  target_compile_options(test_module_data PRIVATE ${SOTC_PORT_WARNINGS})
  sotc_low_memory(test_module_data)
  add_test(NAME test_module_data COMMAND test_module_data)

  add_executable(test_lowmem tests/test_lowmem.c)
  target_link_libraries(test_lowmem PRIVATE sotc_runtime)
  target_include_directories(test_lowmem PRIVATE tests)
  target_compile_options(test_lowmem PRIVATE ${SOTC_PORT_WARNINGS})
  sotc_low_memory(test_lowmem)
  add_test(NAME test_lowmem COMMAND test_lowmem WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})

  foreach(test test_sdk_cdvd test_sdk_sif test_sdk_kernel test_sdk_pad test_sdk_graph test_sdk_dma
    test_sdk_hostfs test_sdk_mc2)
    add_executable(${test} tests/${test}.c)
    target_link_libraries(${test} PRIVATE sotc_sdk sotc_synthetic)
    target_include_directories(${test} PRIVATE tests)
    target_compile_options(${test} PRIVATE ${SOTC_PORT_WARNINGS})
    sotc_low_memory(${test})
    add_test(NAME ${test} COMMAND ${test} WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})
  endforeach()

  foreach(test test_pad)
    add_executable(${test} tests/${test}.c)
    target_link_libraries(${test} PRIVATE sotc_platform)
    target_include_directories(${test} PRIVATE tests)
    target_compile_options(${test} PRIVATE ${SOTC_PORT_WARNINGS})
    add_test(NAME ${test} COMMAND ${test} WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})
  endforeach()

  # The GPU backend against the reference backend. Exits 77 (skipped) when
  # no GPU device can be created, as on CI.
  if(SOTC_PORT_SDL)
    add_executable(test_gs_thread tests/test_gs_thread.c)
    target_link_libraries(test_gs_thread PRIVATE sotc_platform_sdl)
    target_include_directories(test_gs_thread PRIVATE tests)
    target_compile_options(test_gs_thread PRIVATE ${SOTC_PORT_WARNINGS})
    add_test(NAME test_gs_thread COMMAND test_gs_thread WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})

    add_executable(test_gs_gpu tests/test_gs_gpu.c)
    target_link_libraries(test_gs_gpu PRIVATE sotc_render_gpu)
    target_include_directories(test_gs_gpu PRIVATE tests)
    target_compile_options(test_gs_gpu PRIVATE ${SOTC_PORT_WARNINGS})
    sotc_low_memory(test_gs_gpu)
    add_test(NAME test_gs_gpu COMMAND test_gs_gpu WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})
    set_tests_properties(test_gs_gpu PROPERTIES SKIP_RETURN_CODE 77)

    # SDL3 audio output on the dummy driver. Exits 77 (skipped) without one.
    add_executable(test_sound_out tests/test_sound_out.c)
    target_link_libraries(test_sound_out PRIVATE sotc_sound_sdl)
    target_include_directories(test_sound_out PRIVATE tests)
    target_compile_options(test_sound_out PRIVATE ${SOTC_PORT_WARNINGS})
    sotc_low_memory(test_sound_out)
    add_test(NAME test_sound_out COMMAND test_sound_out WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})
    set_tests_properties(test_sound_out PROPERTIES SKIP_RETURN_CODE 77)

    # The Sound driver's RPC server on that output.
    add_executable(test_sdk_sg2_sdl tests/test_sdk_sg2_sdl.c)
    target_link_libraries(test_sdk_sg2_sdl PRIVATE sotc_sound_sdl)
    target_include_directories(test_sdk_sg2_sdl PRIVATE tests)
    target_compile_options(test_sdk_sg2_sdl PRIVATE ${SOTC_PORT_WARNINGS})
    add_test(NAME test_sdk_sg2_sdl COMMAND test_sdk_sg2_sdl WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})
    set_tests_properties(test_sdk_sg2_sdl PROPERTIES SKIP_RETURN_CODE 77)
  endif()

  # KERNEL's data bound from the Disc image (ADR 0021). Local only: the
  # binding is generated from the owner's KERNEL.XFF (tools/module_data.py,
  # which needs Python with requirements.txt).
  set(SOTC_PORT_KERNEL_XFF "${PROJECT_SOURCE_DIR}/../iso/KERNEL.XFF" CACHE FILEPATH
      "The owner's KERNEL.XFF, for the local-only module data test")
  if(EXISTS "${SOTC_PORT_KERNEL_XFF}")
    find_package(Python3 REQUIRED COMPONENTS Interpreter)
    enable_language(ASM)
    set(module_prefix "") # what the C compiler puts before a symbol's name
    if(WIN32)
      set(module_prefix "_")
    endif()
    set(module_dir "${CMAKE_CURRENT_BINARY_DIR}/module")
    file(GLOB module_sources CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/../src/xff/KERNEL/*.c")
    add_custom_command(OUTPUT "${module_dir}/KERNEL_data.s" "${module_dir}/KERNEL_map.c"
      COMMAND Python3::Interpreter "${PROJECT_SOURCE_DIR}/../tools/module_data.py"
        "${SOTC_PORT_KERNEL_XFF}" "${module_dir}" "--symbol-prefix=${module_prefix}"
      DEPENDS "${PROJECT_SOURCE_DIR}/../tools/module_data.py" "${PROJECT_SOURCE_DIR}/../tools/xff2.py"
        "${SOTC_PORT_KERNEL_XFF}" ${module_sources}
      VERBATIM)
    add_executable(test_module_kernel tests/test_module_kernel.c
      "${module_dir}/KERNEL_data.s" "${module_dir}/KERNEL_map.c")
    target_link_libraries(test_module_kernel PRIVATE sotc_runtime sotc_disc)
    target_include_directories(test_module_kernel PRIVATE tests runtime)
    sotc_low_memory(test_module_kernel)
    add_test(NAME test_module_kernel COMMAND test_module_kernel "${SOTC_PORT_DISC_IMAGE}")
    set_tests_properties(test_module_kernel PROPERTIES SKIP_RETURN_CODE 77)
  endif()

  # Sanitized tests on Windows need the ASan runtime DLL, which sits in
  # Clang's resource directory rather than on PATH. Without it they stop on a
  # "DLL not found" dialog instead of failing.
  if(WIN32 AND SOTC_PORT_SANITIZE)
    execute_process(COMMAND ${CMAKE_C_COMPILER} -print-resource-dir
                    OUTPUT_VARIABLE SOTC_CLANG_RESOURCE_DIR OUTPUT_STRIP_TRAILING_WHITESPACE)
    get_property(SOTC_PORT_TESTS DIRECTORY PROPERTY TESTS)
    set_tests_properties(${SOTC_PORT_TESTS} PROPERTIES
      ENVIRONMENT_MODIFICATION "PATH=path_list_prepend:${SOTC_CLANG_RESOURCE_DIR}/lib/windows")
  endif()
endif()

# A release build inlines across the files each frame goes through (VIF1, VU1
# and the Render translator): about 8% less CPU time on both of its threads.
if(WIN32)
  foreach(lib sotc_sdk sotc_vu1 sotc_render sotc_render_gpu)
    if(TARGET ${lib})
      target_compile_options(${lib} PRIVATE $<$<CONFIG:Release>:-flto=thin>)
    endif()
  endforeach()
endif()
