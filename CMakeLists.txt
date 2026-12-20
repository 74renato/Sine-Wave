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
    src/wrapper/VcvWrapper.cpp
    src/modules/bogaudio/module.cpp
    src/modules/bogaudio/param_quantities.cpp
    src/modules/bogaudio/vco_base.cpp
    src/modules/bogaudio/Additator.cpp
    src/modules/bogaudio/FMOp.cpp
    src/modules/bogaudio/Sine.cpp
    src/modules/bogaudio/dsp/math.cpp
    src/modules/bogaudio/dsp/noise.cpp
    src/modules/bogaudio/dsp/oscillator.cpp
    src/modules/bogaudio/dsp/signal.cpp
    src/modules/bogaudio/dsp/table.cpp
    src/modules/bogaudio/dsp/analyzer.cpp
    src/modules/bogaudio/dsp/envelope.cpp
    src/modules/bogaudio/dsp/filters/experiments.cpp
    src/modules/bogaudio/dsp/filters/filter.cpp
    src/modules/bogaudio/dsp/filters/resample.cpp
    ${sstplugininfra_SOURCE_DIR}/src/cpufeatures.cpp
)

target_include_directories(SineWave PRIVATE
    ${JANSSON_SOURCE_DIR}/src
    ${JANSSON_BINARY_DIR}/include
    ${sstcpputils_SOURCE_DIR}/include
    ${sstplugininfra_SOURCE_DIR}/include
    ${sstrackhelpers_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/assets/Source
    src
    src/wrapper
    src/modules/surge
    src/modules/bogaudio
    src/modules/bogaudio/dsp
    src/modules/bogaudio/lib
)

target_link_libraries(SineWave PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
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
    "$<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/FI${CMAKE_CURRENT_SOURCE_DIR}/src/wrapper/RackHelpersCompatibility.hpp>"
)
