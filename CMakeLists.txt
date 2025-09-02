#cmake_minimum_required(VERSION 3.10)
#project(MatrixLabEngine)
#
#set(CMAKE_CXX_STANDARD 20)
#set(CMAKE_CXX_STANDARD_REQUIRED True)
#
## === JNI include paths ===
#include_directories(
#        "C:\\Java\\Oracle_JDK-23\\include"
#        "C:\\Java\\Oracle_JDK-23\\include\\win32"
#)
#
## === Project headers ===
#include_directories(include)
#
## === Source files ===
#file(GLOB ENGINE_SOURCES src/*.cpp)
#
## === CLI Executable (for testing/debugging) ===
#add_executable(matrixlab-cli ${ENGINE_SOURCES})
#target_link_libraries(matrixlab-cli PRIVATE pthread)
#
## === JNI Shared Library ===
#add_library(mathengine SHARED ${ENGINE_SOURCES})
#target_link_libraries(mathengine PRIVATE pthread)
#
## === Optional for IDE tools like clangd ===
#set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

cmake_minimum_required(VERSION 3.10)
project(MatrixLabEngine)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Find JNI (portable across Win/macOS/Linux) ---
find_package(Java REQUIRED COMPONENTS Development)
find_package(JNI REQUIRED)  # provides JNI_INCLUDE_DIRS and JNI_LIBRARIES

# --- Project headers ---
include_directories(include)

# --- Source files ---
file(GLOB ENGINE_SOURCES src/*.cpp)

# --- CLI Executable (for testing/debugging) ---
add_executable(matrixlab-cli ${ENGINE_SOURCES}
        tests/unit.cpp
        cli/main.cpp)
target_include_directories(matrixlab-cli PRIVATE ${JNI_INCLUDE_DIRS})
# If your CLI embeds/launches the JVM via the Invocation API, link JNI libs:
# target_link_libraries(matrixlab-cli PRIVATE ${JNI_LIBRARIES})

# --- JNI Shared Library (loaded by the JVM) ---
add_library(mathengine SHARED ${ENGINE_SOURCES}
        include/mathengine/c_api.h
        include/mathengine/cpp_api.hpp
        src/engine.cpp
        include/engine.hpp
        src/cpp_api.cpp
        src/c_api.c)
target_include_directories(mathengine PRIVATE ${JNI_INCLUDE_DIRS})
# When the JVM loads this library via JNI, you typically do NOT need to link ${JNI_LIBRARIES}

# --- Threads (portable) ---
find_package(Threads REQUIRED)
target_link_libraries(matrixlab-cli PRIVATE Threads::Threads)
target_link_libraries(mathengine  PRIVATE Threads::Threads)

# --- Optional for IDE tools like clangd ---
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

