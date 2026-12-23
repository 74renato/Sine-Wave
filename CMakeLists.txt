cmake_minimum_required(VERSION 3.22)
project(SineWave VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.4
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(JUCE)
FetchContent_Declare(
    Jansson
    GIT_REPOSITORY https://github.com/akheron/jansson.git
    GIT_TAG v2.14
    GIT_SHALLOW TRUE
)
set(JANSSON_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
FetchContent_MakeAvailable(Jansson)
unset(CMAKE_POLICY_VERSION_MINIMUM)
FetchContent_GetProperties(Jansson SOURCE_DIR JANSSON_SOURCE_DIR BINARY_DIR JANSSON_BINARY_DIR)

FetchContent_Declare(
    SSTCppUtils
    GIT_REPOSITORY https://github.com/surge-synthesizer/sst-cpputils.git
    GIT_TAG 9418be4d6e059e236db43f99925f46492203ec55
)
FetchContent_GetProperties(SSTCppUtils)
if(NOT sstcpputils_POPULATED)
    FetchContent_Populate(SSTCppUtils)
endif()

FetchContent_Declare(
    SSTPluginInfra
    GIT_REPOSITORY https://github.com/surge-synthesizer/sst-plugininfra.git
    GIT_TAG 49ee7eb761bc06d0c0a012659f975d59b868e3e8
)
FetchContent_GetProperties(SSTPluginInfra)
if(NOT sstplugininfra_POPULATED)
    FetchContent_Populate(SSTPluginInfra)
endif()

FetchContent_Declare(
    SSTRackHelpers
    GIT_REPOSITORY https://github.com/surge-synthesizer/sst-rackhelpers.git
    GIT_TAG 75c7b4efb5371d343f0f56fcfaec54cbd9ea3247
)
FetchContent_GetProperties(SSTRackHelpers)
if(NOT sstrackhelpers_POPULATED)
    FetchContent_Populate(SSTRackHelpers)
endif()

foreach(lib
    "SurgeFmt|https://github.com/fmtlib/fmt.git|a33701196adfad74917046096bf5a2aa0ab0bb50"
    "SurgeSimde|https://github.com/simd-everywhere/simde.git|71fd833d9666141edcd1d3c109a80e228303d8d7"
    "SurgeTuning|https://github.com/surge-synthesizer/tuning-library.git|4cbe55f2da86c0302368a681406553a1dd7074dd"
    "SurgePEGTL|https://github.com/taocpp/PEGTL.git|64af78c6a7959cd5753ad165ec9f65591aa96f2d"
    "SSTWaveshapers|https://github.com/surge-synthesizer/sst-waveshapers.git|42bfa678e4f2447d0f4c9a51b7ba7ea68f6da108"
    "SSTEffects|https://github.com/surge-synthesizer/sst-effects.git|43a54d94370986f7fe92931493435f2a8b67603f")
    string(REPLACE "|" ";" parts "${lib}")
    list(GET parts 0 libName)
    list(GET parts 1 libUrl)
    list(GET parts 2 libTag)
    FetchContent_Declare(${libName} GIT_REPOSITORY ${libUrl} GIT_TAG ${libTag})
    string(TOLOWER ${libName} libLower)
    FetchContent_GetProperties(${libName})
    if(NOT ${libLower}_POPULATED)
        FetchContent_Populate(${libName})
    endif()
endforeach()

set(SST_BASIC_BLOCKS_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(SST_FILTERS_BUILD_TESTS OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    SSTBasicBlocks
    GIT_REPOSITORY https://github.com/surge-synthesizer/sst-basic-blocks.git
    GIT_TAG ae9c7e4f3ab58c9b26c5b45995a8adc16ec0830d
)
FetchContent_Declare(
    SSTFilters
    GIT_REPOSITORY https://github.com/surge-synthesizer/sst-filters.git
    GIT_TAG 9eb74b595c0fc244fdd67452fc17948edec4cf28
)
FetchContent_MakeAvailable(SSTBasicBlocks SSTFilters)

# Sorgenti VCV originali, non modificati. I namespace sono rinominati (rack, bogaudio) per
# non collidere con il resto del plugin; JUCE vede solo src/vcvhost/VcvHost.h.
set(BOG src/original/bogaudio/src)
set(SG src/original/surge)
include(src/original/moduli.cmake)   # generato da tools/aggiungi_modulo.sh
file(GLOB_RECURSE VCV_DSP_SOURCES CONFIGURE_DEPENDS ${BOG}/dsp/*.cpp)
add_library(vcv_original STATIC
    src/vcvhost/VcvHost.cpp
    ${BOG}/module.cpp
    ${BOG}/widgets.cpp
    ${BOG}/menu.cpp
    ${BOG}/utils.cpp
    ${BOG}/rack_overrides.cpp
    ${BOG}/param_quantities.cpp
    ${VCV_MODULE_SOURCES}
    ${VCV_DSP_SOURCES}
)
target_include_directories(vcv_original PRIVATE src/vcvhost external/Rack-SDK ${BOG} ${BOG}/dsp ${BOG}/../lib
    ${JANSSON_SOURCE_DIR}/src ${JANSSON_BINARY_DIR}/include)
target_compile_definitions(vcv_original PRIVATE rack=rack_vcv bogaudio=bogaudio_vcv _USE_MATH_DEFINES)
target_compile_options(vcv_original PRIVATE $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-msse4.2> $<$<CXX_COMPILER_ID:MSVC>:/utf-8 /Zc:__cplusplus>)
target_include_directories(vcv_original PRIVATE ${surgesimde_SOURCE_DIR})
set_target_properties(vcv_original PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_link_libraries(vcv_original PUBLIC jansson)

# Surge XT: motore originale + moduli Mixer e Filter originali
add_library(surge_sqlite STATIC ${SG}/sqlite/sqlite3.c)
target_include_directories(surge_sqlite PUBLIC ${SG}/sqlite)
set_target_properties(surge_sqlite PROPERTIES POSITION_INDEPENDENT_CODE ON)
if(NOT MSVC)
    target_compile_options(surge_sqlite PRIVATE -w)
endif()

file(GLOB TINYXML_SOURCES ${sstplugininfra_SOURCE_DIR}/libs/tinyxml/src/*.cpp)
file(GLOB STRNATCMP_SOURCES ${sstplugininfra_SOURCE_DIR}/libs/strnatcmp/src/*.cpp ${sstplugininfra_SOURCE_DIR}/libs/strnatcmp/*.cpp)
set(SURGE_ENGINE_FILES DebugHelpers ModulationSource Parameter SurgePatch SurgeStorage UserDefaults
    WAVFileSupport FxPresetAndClipboardManager ModulatorPresetManager PatchDB PatchDBQueryParser
    SkinModel SkinModelImpl SkinColors SkinFonts dsp/Wavetable dsp/WavetableScriptEvaluator
    dsp/modulators/MSEGModulationHelper dsp/modulators/FormulaModulationHelper)
set(SURGE_ENGINE_SOURCES "")
foreach(file ${SURGE_ENGINE_FILES})
    list(APPEND SURGE_ENGINE_SOURCES ${SG}/common/${file}.cpp)
endforeach()
set(SURGE_MAJOR_VERSION 1)
set(SURGE_SUB_VERSION 3)
set(SURGE_RELEASE_NUMBER 3)
set(SURGE_RELEASE_VERSION "1.3.3")
set(SURGE_BUILD_IS_RELEASE false)
set(SURGE_BUILD_HASH "304f6dc")
set(SURGE_FULL_VERSION "1.3.3-304f6dc")
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/${SG}/common/version.cpp.in ${CMAKE_BINARY_DIR}/gen/surge_version.cpp)
configure_file(${sstplugininfra_SOURCE_DIR}/src/paths_subst.cpp.in ${CMAKE_BINARY_DIR}/gen/paths_subst.cpp)
if(WIN32)
    set(PLUGININFRA_PLATFORM paths_windows.cpp misc_windows.cpp)
elseif(APPLE)
    set(PLUGININFRA_PLATFORM paths_macos.mm misc_macos.mm)
else()
    set(PLUGININFRA_PLATFORM paths_linux.cpp misc_linux.cpp)
endif()
list(TRANSFORM PLUGININFRA_PLATFORM PREPEND ${sstplugininfra_SOURCE_DIR}/src/)

add_library(surge_original STATIC
    src/vcvhost/VcvSurge.cpp
    src/vcvhost/SurgeEngineStubs.cpp
    ${SG}/rack/XTModule.cpp
    ${SURGE_ENGINE_SOURCES}
    ${TINYXML_SOURCES}
    ${STRNATCMP_SOURCES}
    ${CMAKE_BINARY_DIR}/gen/surge_version.cpp
    ${CMAKE_BINARY_DIR}/gen/paths_subst.cpp
    ${sstplugininfra_SOURCE_DIR}/src/cpufeatures.cpp
    ${PLUGININFRA_PLATFORM}
)
target_include_directories(surge_original PRIVATE
    ${sstfilters_SOURCE_DIR}/include ${sstbasicblocks_SOURCE_DIR}/include
    src/vcvhost ${SG}/rack ${SG}/common ${SG}/common/dsp ${SG}/common/dsp/filters
    ${SG}/common/dsp/oscillators ${SG}/common/dsp/utilities ${SG}/common/dsp/vembertech
    ${SG}/common/dsp/modulators ${SG}/common/dsp/effects
    external/Rack-SDK
    ${JANSSON_SOURCE_DIR}/src ${JANSSON_BINARY_DIR}/include
    ${surgefmt_SOURCE_DIR}/include ${surgesimde_SOURCE_DIR} ${surgetuning_SOURCE_DIR}/include
    ${surgepegtl_SOURCE_DIR}/include
    ${sstcpputils_SOURCE_DIR}/include ${sstplugininfra_SOURCE_DIR}/include ${sstrackhelpers_SOURCE_DIR}/include
    ${sstwaveshapers_SOURCE_DIR}/include ${ssteffects_SOURCE_DIR}/include
    ${sstplugininfra_SOURCE_DIR}/libs/tinyxml/include ${sstplugininfra_SOURCE_DIR}/libs/tinyxml/include/tinyxml
    ${sstplugininfra_SOURCE_DIR}/libs/strnatcmp)
target_compile_definitions(surge_original PRIVATE
    rack=rack_vcv _USE_MATH_DEFINES
    SURGE_COMPILE_BLOCK_SIZE=8 HAS_JUCE=0 SKIP_JUCE=1 HAS_LUA=0 SURGE_SKIP_ODDSOUND_MTS=1 SURGE_SKIP_LUA=1
    SURGE_SKIP_JUCE_FOR_RACK=1 TIXML_USE_STL=1 FMT_HEADER_ONLY=1
    $<$<PLATFORM_ID:Linux>:LINUX=1> $<$<PLATFORM_ID:Windows>:WINDOWS=1 NOMINMAX WIN32_LEAN_AND_MEAN>
    $<$<PLATFORM_ID:Darwin>:MAC=1>)
target_compile_options(surge_original PRIVATE
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-msse4.2>
    $<$<CXX_COMPILER_ID:MSVC>:/utf-8 /Zc:__cplusplus>)
set_target_properties(surge_original PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_link_libraries(surge_original PUBLIC jansson surge_sqlite sst-basic-blocks sst-filters)
if(WIN32)
    target_link_libraries(surge_original PUBLIC shell32 ole32 shlwapi)
endif()

# Etichette originali dei moduli (generate in assets/panels)
file(GLOB RACK_PNG CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/assets/panels/*.png)
juce_add_binary_data(rack_assets HEADER_NAME RackAssets.h NAMESPACE RackAssets SOURCES ${RACK_PNG})
set_target_properties(rack_assets PROPERTIES POSITION_INDEPENDENT_CODE ON)

juce_add_plugin(SineWave
    COMPANY_NAME "G74Renato"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE G74r
    PLUGIN_CODE SnWv
    FORMATS VST3
    PRODUCT_NAME "Sine-Wave"
)

juce_generate_juce_header(SineWave)

target_sources(SineWave PRIVATE
    src/PluginProcessor.cpp
    src/PluginEditor.cpp
)

target_include_directories(SineWave PRIVATE
    ${JANSSON_SOURCE_DIR}/src
    ${JANSSON_BINARY_DIR}/include
    ${sstcpputils_SOURCE_DIR}/include
    ${sstplugininfra_SOURCE_DIR}/include
    ${sstrackhelpers_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/assets/Source
    src
)

target_link_libraries(SineWave PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
    vcv_original
    surge_original
    rack_assets
    jansson
    sst-basic-blocks
    sst-filters
)

target_compile_definitions(SineWave PUBLIC
    _USE_MATH_DEFINES
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    SURGE_COMPILE_BLOCK_SIZE=32
)

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_compile_definitions(SineWave PUBLIC LINUX=1)
endif()

target_compile_options(SineWave PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/Zc:__cplusplus>
)
