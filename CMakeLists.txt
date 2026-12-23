cmake_minimum_required(VERSION 3.20)

project(AetherEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()
FetchContent_Declare(raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.tar.gz
)
FetchContent_MakeAvailable(raylib)

add_executable(AetherSandbox
    Sandbox/main.cpp
    Engine/Core/Application.cpp
    Engine/Math/Vector3.cpp
    Engine/Inventory/Inventory.cpp
)

target_link_libraries(AetherSandbox PRIVATE raylib)

target_include_directories(AetherSandbox PRIVATE
    Engine/Core
)

add_executable(MemWrite
    Tools/MemWrite.cpp
)
add_executable(Test
    Tools/Test.cpp
)
add_executable(ByteTask
    Tools/ByteTask.cpp
)
