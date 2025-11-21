# Minimum CMake version
cmake_minimum_required(VERSION 3.22)

# Project name and version
project(SpectraFreeze VERSION 0.1.0)

# C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add JUCE
add_subdirectory(modules/JUCE)

# Create the plugin target
juce_add_plugin(SpectraFreeze
    COMPANY_NAME "javierlemus9"                    # Change this to your name/alias
    PLUGIN_MANUFACTURER_CODE JAL9              # 4 characters, change to your initials
    PLUGIN_CODE Sfre                           # 4 characters unique to this plugin
    FORMATS AU VST3 Standalone                 # We'll add AAX later (requires Pro Tools SDK)
    PRODUCT_NAME "SpectraFreeze"
    IS_SYNTH FALSE                             # This is an effect, not a synth
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE               # Automatically installs after building
    VST3_COPY_DIR "$ENV{HOME}/Library/Audio/Plug-Ins/VST3"
    AU_COPY_DIR "$ENV{HOME}/Library/Audio/Plug-Ins/Components"
)

# Source files
target_sources(SpectraFreeze
    PRIVATE
        source/PluginProcessor.cpp
        source/PluginEditor.cpp
	source/PluginProcessor.h
	source/PluginEditor.h
)

source_group("Source Files" FILES
	source/PluginProcessor.cpp
        source/PluginEditor.cpp
)

source_group("Header Files" FILES
    source/PluginProcessor.h
    source/PluginEditor.h
)

# Link JUCE modules we need
target_link_libraries(SpectraFreeze
    PRIVATE
        juce::juce_audio_basics
        juce::juce_audio_devices
        juce::juce_audio_formats
        juce::juce_audio_plugin_client
        juce::juce_audio_processors
        juce::juce_audio_utils
        juce::juce_core
        juce::juce_data_structures
        juce::juce_dsp                         # Critical for FFT!
        juce::juce_events
        juce::juce_graphics
        juce::juce_gui_basics
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

# Compiler definitions
target_compile_definitions(SpectraFreeze
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        #JUCE_DISPLAY_SPLASH_SCREEN=0           # Remove JUCE splash screen
)