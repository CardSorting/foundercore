cmake_minimum_required(VERSION 3.16)
project(foundercore LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(raylib REQUIRED)

set(SOURCES
    src/main.cpp
    src/App.cpp
    src/PixelCanvas.cpp
    src/Palette.cpp
    src/SceneDirector.cpp
    src/BeatTimeline.cpp
    src/SpriteRenderer.cpp
    src/TextBox.cpp
    src/TimelineBar.cpp
    src/NodeSprite.cpp
    src/PacketFlow.cpp
    src/FrameExporter.cpp
    src/AudioEngine.cpp
    src/TemporalScarring.cpp
    src/InterpretationLayer.cpp
    src/ArchaeologyLayer.cpp
)

add_executable(foundercore ${SOURCES})
target_include_directories(foundercore PRIVATE src)
target_link_libraries(foundercore raylib)

# macOS: raylib needs CoreFoundation, IOKit, AudioToolbox, etc.
if(APPLE)
    find_library(COREFOUNDATION CoreFoundation)
    find_library(IOKIT IOKit)
    find_library(COCOA Cocoa)
    find_library(OPENGL OpenGL)
    find_library(AUDIOTOOLBOX AudioToolbox)
    find_library(COREAUDIO CoreAudio)
    target_link_libraries(foundercore ${COREFOUNDATION} ${IOKIT} ${COCOA} ${OPENGL} ${AUDIOTOOLBOX} ${COREAUDIO})
endif()