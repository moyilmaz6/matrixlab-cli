cmake_minimum_required(VERSION 3.10)
project(MatrixLabEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Find JNI (portable) ---
find_package(Java REQUIRED COMPONENTS Development)
find_package(JNI  REQUIRED)  # JNI_INCLUDE_DIRS / JNI_LIBRARIES

# --- Project headers ---
include_directories(include)

# --- Sources ---
# (Consider listing explicitly; GLOB is okay if you accept its tradeoffs)
file(GLOB ENGINE_SOURCES CONFIGURE_DEPENDS src/*.cpp)

# --- CLI Executable (for testing/debugging) ---
add_executable(matrixlab-cli
        ${ENGINE_SOURCES}
        tests/unit.cpp
        cli/main.cpp
)
target_include_directories(matrixlab-cli PRIVATE ${JNI_INCLUDE_DIRS})
# If your CLI embeds the JVM via Invocation API, uncomment:
# target_link_libraries(matrixlab-cli PRIVATE ${JNI_LIBRARIES})

# --- JNI Shared Library (loaded by the JVM) ---
add_library(mathengine SHARED ${ENGINE_SOURCES})
target_include_directories(mathengine PRIVATE ${JNI_INCLUDE_DIRS})

# Name it consistently everywhere
set_target_properties(mathengine PROPERTIES OUTPUT_NAME "mathengine")

# Threads (portable)
find_package(Threads REQUIRED)
target_link_libraries(matrixlab-cli PRIVATE Threads::Threads)
target_link_libraries(mathengine  PRIVATE Threads::Threads)

# Platform-specific niceties
if(APPLE)
    # Good rpath defaults for a dylib loaded by Java
    set_target_properties(mathengine PROPERTIES
            MACOSX_RPATH ON
            INSTALL_NAME_DIR "@rpath"
    )
elseif(WIN32)
    # Usually JNIEXPORT is enough; this is a safe helper
    set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)
endif()

# --- Stage artifacts to a stable path for CI uploads ---
# Resulting files:
#   build-out/macos-aarch64/libmathengine.dylib
#   build-out/linux-x86_64/libmathengine.so
#   build-out/windows-x86_64/mathengine.dll
if(APPLE)
    set(_triplet "macos-aarch64")   # change to macos-x86_64 if you build on Intel
    set(_outname "libmathengine.dylib")
elseif(WIN32)
    set(_triplet "windows-x86_64")
    set(_outname "mathengine.dll")
else()
    set(_triplet "linux-x86_64")
    set(_outname "libmathengine.so")
endif()

add_custom_command(TARGET mathengine POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory
        ${CMAKE_SOURCE_DIR}/build-out/${_triplet}
        COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:mathengine>
        ${CMAKE_SOURCE_DIR}/build-out/${_triplet}/${_outname}
        COMMENT "Staging native to build-out/${_triplet}/${_outname}"
)

# Helpful for IDEs (clangd, VSCode)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
