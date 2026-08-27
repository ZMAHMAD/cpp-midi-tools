cmake_minimum_required(VERSION 3.16)
include(FetchContent)
project(MidiTools)

FetchContent_Declare(
	libremidi
	GIT_REPOSITORY https://github.com/celtera/libremidi
    GIT_TAG        master
)

FetchContent_MakeAvailable(libremidi)

add_executable(MidiTools src/main.cpp)
target_link_libraries(MidiTools PRIVATE libremidi)
