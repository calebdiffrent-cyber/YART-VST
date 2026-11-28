cmake_minimum_required(VERSION 3.22)
project(YART VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Point JUCE_DIR at a JUCE checkout/install, or set YART_FETCH_JUCE=ON to fetch JUCE.
option(YART_FETCH_JUCE "Fetch JUCE from GitHub" OFF)
if(YART_FETCH_JUCE)
    include(FetchContent)
    FetchContent_Declare(JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG 8.0.10
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(JUCE)
else()
    find_package(JUCE CONFIG REQUIRED)
endif()

juce_add_plugin(YART
    COMPANY_NAME "YART Audio"
    BUNDLE_ID "com.yartaudio.yart"
    PLUGIN_MANUFACTURER_CODE Yart
    PLUGIN_CODE Yart
    FORMATS VST3 Standalone
    PRODUCT_NAME "YART"
    DESCRIPTION "Graffiti-inspired multi-effect audio plugin"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

juce_generate_juce_header(YART)
target_sources(YART PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
    Source/CharacterAnimation.cpp
    Source/SmokeParticles.cpp
    Source/BlinkerController.cpp
)
target_compile_definitions(YART PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)
target_link_libraries(YART PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_gui_extra
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)
