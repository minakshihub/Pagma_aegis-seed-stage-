cmake_minimum_required(VERSION 3.14)
project(AegisGateway VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

# Executable compilation commented out during architectural validation phase
# add_executable(aegis_router src/instruction_router.cpp)
