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

# Sorgenti VCV originali, non modificati. I namespace sono rinominati per non
# collidere con i moduli non ancora migrati.
set(BOG src/original/bogaudio/src)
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
target_include_directories(vcv_original PRIVATE src/vcvhost ${BOG} ${BOG}/dsp ${BOG}/../lib
    ${JANSSON_SOURCE_DIR}/src ${JANSSON_BINARY_DIR}/include)
target_compile_definitions(vcv_original PRIVATE rack=rack_vcv bogaudio=bogaudio_vcv _USE_MATH_DEFINES)
target_compile_options(vcv_original PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8 /Zc:__cplusplus>)
set_target_properties(vcv_original PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_link_libraries(vcv_original PUBLIC jansson)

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
    src/wrapper/VcvWrapper.cpp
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
)

target_link_libraries(SineWave PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
    vcv_original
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
