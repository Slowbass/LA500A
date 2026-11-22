cmake_minimum_required(VERSION 3.22)
project(LA500A VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# JUCE : téléchargé automatiquement (ou fourni via -DJUCE_DIR=...)
if(DEFINED JUCE_DIR)
    add_subdirectory(${JUCE_DIR} JUCE)
else()
    include(FetchContent)
    FetchContent_Declare(JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG 8.0.4
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(JUCE)
endif()

# Formats : VST3 (pour Cubase) + application autonome (pour tester sans Cubase)
set(LA_FORMATS VST3 Standalone CACHE STRING "Formats de plugin à construire")

juce_add_plugin(LA500A
    PRODUCT_NAME "LA500A"
    COMPANY_NAME "Ali"
    BUNDLE_ID "fr.ali.la500a"
    PLUGIN_MANUFACTURER_CODE Alik
    PLUGIN_CODE La5a
    FORMATS ${LA_FORMATS}
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    VST3_CATEGORIES Fx Dynamics
    COPY_PLUGIN_AFTER_BUILD FALSE)

target_sources(LA500A PRIVATE
    src/PluginProcessor.cpp
    src/PluginEditor.cpp)

target_include_directories(LA500A PRIVATE src generated)

target_compile_definitions(LA500A PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_DISPLAY_SPLASH_SCREEN=0)

if(MSVC)
    # Les noms des commandes sont en UTF-8 (accents)
    target_compile_options(LA500A PRIVATE /utf-8)
endif()

target_link_libraries(LA500A
    PRIVATE
        juce::juce_audio_utils
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)
