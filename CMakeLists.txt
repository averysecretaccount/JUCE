cmake_minimum_required(VERSION 3.20)
project(YtStemPlugin VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include JUCE (Assumes juce/ folder exists in root)
add_subdirectory(juce)

juce_add_plugin(YtStemPlugin
    NAME "YtStem"
    COMPANY_NAME "NoTrack AI"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE "NtAI"
    PLUGIN_CODE "YtSt"
    FORMATS Standalone AU VST3
    PRODUCT_NAME "YtStem VST"
)

target_sources(YtStemPlugin PRIVATE
    Source/Main.cpp
    Source/GreyRoundedUI.h
    Source/MainComponent.h
)

target_include_directories(YtStemPlugin PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)