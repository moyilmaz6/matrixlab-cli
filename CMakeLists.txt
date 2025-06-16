cmake_minimum_required(VERSION 3.10)
project(MatrixLabEngine)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# === JNI include paths ===
include_directories(
        "C:\\Java\\Oracle_JDK-23\\include"
        "C:\\Java\\Oracle_JDK-23\\include\\win32"
)

# === Project headers ===
include_directories(include)

# === Source files ===
file(GLOB ENGINE_SOURCES src/*.cpp)

# === CLI Executable (for testing/debugging) ===
add_executable(matrixlab-cli ${ENGINE_SOURCES})
target_link_libraries(matrixlab-cli PRIVATE pthread)

# === JNI Shared Library ===
add_library(mathengine SHARED ${ENGINE_SOURCES})
target_link_libraries(mathengine PRIVATE pthread)

# === Optional for IDE tools like clangd ===
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
