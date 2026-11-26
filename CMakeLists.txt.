cmake_minimum_required(VERSION 3.22)

project(NordicGain VERSION 0.1.0)

include(FetchContent)

FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.6
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(JUCE)

juce_add_plugin(NordicGain
    COMPANY_NAME "Nordic Vision"
    PLUGIN_MANUFACTURER_CODE Nord
    PLUGIN_CODE Ngai
    FORMATS VST3
    PRODUCT_NAME "Nordic Gain"
)

target_sources(NordicGain PRIVATE Plugin.cpp)

target_compile_features(NordicGain PRIVATE cxx_std_17)

target_compile_definitions(NordicGain PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(NordicGain PRIVATE
    juce::juce_audio_utils
)
