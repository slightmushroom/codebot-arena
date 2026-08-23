cmake_minimum_required(VERSION 3.16)
project(codebot_arena VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(codebot_core
    src/Types.cpp
    src/User.cpp
    src/CodeEditor.cpp
    src/ThinkingEngine.cpp
    src/SimulationEngine.cpp
    src/ReplaySystem.cpp
    src/MistakeDetectionEngine.cpp
    src/FeedbackEngine.cpp
    src/StrategyComparisonMode.cpp
)
target_include_directories(codebot_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(codebot_arena src/main.cpp)
target_link_libraries(codebot_arena PRIVATE codebot_core)

enable_testing()
add_subdirectory(tests)
