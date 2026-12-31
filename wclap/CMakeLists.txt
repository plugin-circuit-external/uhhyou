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
set(LatticeReverb SIZE 1010 560 FEATURES stereo)
set(EnvelopedSine SIZE 1010 800 FEATURES synthesizer stereo)
set(NAME "")
foreach(candidate LatticeReverb EnvelopedSine)
    string(TOLOWER "${candidate}" lower)
    if(lower STREQUAL CIRCUIT_FORGE_BUNDLE)
        set(NAME "${candidate}")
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
    circuit_forge_vst3_module(uhhyou BUNDLE "${BUNDLE}" ID io.github.ryukau.${CIRCUIT_FORGE_BUNDLE} DESCRIPTION "${DESCRIPTION}" ${${NAME}})
endif()
