cmake_minimum_required(VERSION 3.28.0)

# set the project name and version
project(design_patterns VERSION 1.0)

# define C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)


## behavioral 
add_executable(chainOfResponsability src/behavioral/chain_of_responsability.cpp)
add_executable(commandPattern src/behavioral/command_pattern.cpp)
add_executable(mediatorPattern src/behavioral/mediator_pattern.cpp)

