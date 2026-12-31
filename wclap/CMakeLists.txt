# One of the Uhhyou Plugins as a WCLAP, CIRCUIT_FORGE_BUNDLE says which: the name of a plugin's folder in small letters.
# See docs/vst3.md in circuit-forge.
cmake_minimum_required(VERSION 3.25)
project(uhhyou VERSION 0.71.0 LANGUAGES C CXX ASM)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CIRCUIT_FORGE "${CMAKE_CURRENT_LIST_DIR}/../../circuit-forge" CACHE PATH "circuit-forge checkout")
set(CIRCUIT_FORGE_BUNDLE "latticereverb" CACHE STRING "Which plugin")
include("${CIRCUIT_FORGE}/cmake/circuit-forge-vst3.cmake")

# Folder, size of the editor and features of each
set(PLUGINS
    "AccumulativeRingMod SIZE 590 480 FEATURES stereo"
    "CombDistortion SIZE 390 390 FEATURES distortion stereo"
    "EnvelopedSine SIZE 914 780 FEATURES synthesizer stereo"
    "FDN64Reverb SIZE 700 530 FEATURES reverb stereo"
    "FeedbackPhaser SIZE 480 470 FEATURES phaser stereo"
    "L3Reverb SIZE 1266 650 FEATURES reverb stereo"
    "L4Reverb SIZE 1278 650 FEATURES reverb stereo"
    "LatticeReverb SIZE 750 570 FEATURES stereo"
    "LongPhaser SIZE 772 435 FEATURES phaser stereo"
    "MatrixShifter SIZE 480 530 FEATURES frequency-shifter stereo"
    "NarrowingDelay SIZE 310 560 FEATURES delay stereo"
    "OrdinaryPhaser SIZE 772 435 FEATURES phaser stereo"
    "ParallelComb SIZE 540 420 FEATURES stereo"
    "ParallelDetune SIZE 902 520 FEATURES chorus stereo"
    "PitchShiftDelay SIZE 535 550 FEATURES pitch-shifter delay stereo"
    "SevenDelay SIZE 960 330 FEATURES delay stereo"
    "UltrasonicRingMod SIZE 470 410 FEATURES stereo")
set(NAME "")
foreach(plugin ${PLUGINS})
    separate_arguments(plugin)
    list(POP_FRONT plugin candidate)
    string(TOLOWER "${candidate}" lower)
    if(lower STREQUAL CIRCUIT_FORGE_BUNDLE)
        set(NAME "${candidate}")
        set(SETTINGS ${plugin})
    endif()
endforeach()
if(NOT NAME)
    message(FATAL_ERROR "No plugin is called ${CIRCUIT_FORGE_BUNDLE}")
endif()

# its description, as in port.toml
file(READ "${CMAKE_CURRENT_LIST_DIR}/port.toml" PORT)
string(REGEX MATCH "\\[bundle\\.${CIRCUIT_FORGE_BUNDLE}\\][^[]*description = \"([^\"]*)\"" _ "${PORT}")
set(DESCRIPTION "${CMAKE_MATCH_1}")

set(ROOT "${CMAKE_CURRENT_LIST_DIR}/..")
set(SRC "${ROOT}/${NAME}/source")
set(BUNDLE "${CMAKE_BINARY_DIR}/${CIRCUIT_FORGE_BUNDLE}.wclap")
file(GLOB sources CONFIGURE_DEPENDS "${SRC}/*.cpp" "${SRC}/dsp/*.cpp" "${SRC}/gui/*.cpp")
add_executable(uhhyou ${sources} "${ROOT}/common/gui/splash.cpp" "${ROOT}/common/gui/style.cpp")
target_include_directories(uhhyou PRIVATE "${ROOT}/common")

# The Vector Class Library is written for SSE. Emscripten has these intrinsics on WebAssembly's 128 bit, as plain headers that
# wasi-sdk's clang takes as well.
set(SSE "${CIRCUIT_FORGE_ROOT}/.toolchains/emsdk-7.0.0/upstream/emscripten/system/include/compat")
foreach(header xmmintrin emmintrin pmmintrin tmmintrin smmintrin)
    file(CONFIGURE OUTPUT "${CMAKE_BINARY_DIR}/sse/${header}.h" CONTENT "#include \"${SSE}/${header}.h\"\n")
endforeach()
file(CONFIGURE OUTPUT "${CMAKE_BINARY_DIR}/sse/x86intrin.h" CONTENT "#include <smmintrin.h>\n")
target_include_directories(uhhyou PRIVATE "${CMAKE_BINARY_DIR}/sse")
target_compile_definitions(uhhyou PRIVATE __SSE__=1 __SSE2__=1 __SSE3__=1 __SSSE3__=1 __SSE4_1__=1)

if(EMSCRIPTEN)
    circuit_forge_vst3_editor(uhhyou BUNDLE "${BUNDLE}" RESOURCES "${ROOT}/common/resource/Fonts/Tinos-BoldItalic.ttf")
else()
    circuit_forge_vst3_module(uhhyou BUNDLE "${BUNDLE}" ID io.github.ryukau.${CIRCUIT_FORGE_BUNDLE} DESCRIPTION "${DESCRIPTION}" ${SETTINGS})
endif()
