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
    src/modules/bogaudio/Additator.cpp
    src/modules/bogaudio/FMOp.cpp
    src/modules/bogaudio/Sine.cpp
    src/modules/bogaudio/dsp/math.cpp
    src/modules/bogaudio/dsp/oscillator.cpp
    src/modules/bogaudio/dsp/signal.cpp
    src/modules/bogaudio/dsp/table.cpp
    src/modules/bogaudio/dsp/envelope.cpp
    src/modules/bogaudio/dsp/filters/experiments.cpp
    src/modules/bogaudio/dsp/filters/resample.cpp
)

target_include_directories(SineWave PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/assets/Source
    src
    src/wrapper
    src/modules/bogaudio
    src/modules/bogaudio/dsp
)

target_link_libraries(SineWave PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)

target_compile_definitions(SineWave PUBLIC
    _USE_MATH_DEFINES
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)
