cmake_minimum_required(VERSION 3.22)
project(YtStemVST VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Fetch JUCE automatically
include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG v7.0.12 # Stable version recommended over master for builds
)
FetchContent_MakeAvailable(JUCE)

# Define your VST3 plugin
juce_add_plugin(YtStemVST
    COMPANY_NAME YourName
    IS_BINARY_ONLY FALSE
    PLUGIN_MANUFACTURER_CODE YtSt
    PLUGIN_CODE Stm1
    FORMATS VST3 Standalone
    PRODUCT_NAME "YtStem VST"
)

# Link JUCE audio utilities
target_link_libraries(YtStemVST
    PRIVATE
        juce::juce_audio_utils
        juce::juce_recommended_config_flags
)

# Optional: Add source files if you have them
# target_sources(YtStemVST PRIVATE src/main.cpp src/PluginProcessor.cpp)
