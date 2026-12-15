
cmake_minimum_required(VERSION 3.16)

project(
    Project
    VERSION 0.1.0
    DESCRIPTION "Music Journal with automatic Binary Save"
    LANGUAGES CXX
)

get_filename_component(
    SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}" REALPATH
)

# Find Python
find_package(
    Python COMPONENTS Interpreter Development.Module REQUIRED
)

# Automatically discover pybind11 through Python
execute_process(
    COMMAND "${Python_EXECUTABLE}" -m pybind11 --cmakedir
    OUTPUT_VARIABLE PYBIND11_CMAKE_DIR
    OUTPUT_STRIP_TRAILING_WHITESPACE
    COMMAND_ERROR_IS_FATAL ANY
)

find_package(
    pybind11 CONFIG REQUIRED
    PATHS "${PYBIND11_CMAKE_DIR}"
    NO_DEFAULT_PATH
)

# C++ executable
file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS
    "${SRC_DIR}/src/*.cpp"
)

add_executable(export ${PROJECT_SOURCES})

target_include_directories(export PRIVATE
    "${SRC_DIR}/include/music-journal"
)

# Python extension module
pybind11_add_module(music_journal
    bindings/bindings.cpp
    bindings/binding_albums.cpp
    bindings/binding_artist.cpp
    bindings/binding_linkedList.cpp
    bindings/binding_dLinkedList.cpp
    bindings/binding_saveFeatures.cpp 
    bindings/binding_loadFeatures.cpp 

    src/albums.cpp
    src/artist.cpp
    src/dLinkedList.cpp
    src/linkedList.cpp
    src/loadFeatures.cpp 
    src/saveFeatures.cpp
)

target_include_directories(music_journal PRIVATE
    "${SRC_DIR}/include/music-journal"
)

# C++17 for both targets
target_compile_features(export PRIVATE cxx_std_17)
target_compile_features(music_journal PRIVATE cxx_std_17)

# Compile definitions
target_compile_definitions(export PRIVATE HELLO=3)

# Compiler warnings
if(MSVC)
    target_compile_options(export PRIVATE /W4)
    target_compile_options(music_journal PRIVATE /W4)
else()
    target_compile_options(export PRIVATE
        -Wall -Wextra -Wpedantic -Werror -O0
    )

    target_compile_options(music_journal PRIVATE
        -Wall -Wextra -Wpedantic -Werror -O0
    )
endif()

#build
#cmake --build build --parallel

#build c++ exec
#cmake --build build --target export --parallel

#build python module
#cmake --build build --target music_journal --parallel