cmake_minimum_required(VERSION 3.16)
project(loki LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Threads REQUIRED)

add_library(loki STATIC
    src/LevelMutex.cpp
    src/OrderedStatic.cpp
    src/SafeFormat.cpp
    src/Singleton.cpp
    src/SmallObj.cpp
    src/SmartAssert.cpp
    src/SmartPtr.cpp
    src/StrongPtr.cpp
)

target_include_directories(loki PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(loki PUBLIC Threads::Threads)
