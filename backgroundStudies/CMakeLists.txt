
# CMake Stuff
cmake_minimum_required(VERSION 3.20)
project(SIMUANALYSIS)

# Set C++ Standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Assume ROOTSYS
list(APPEND CMAKE_PREFIX_PATH $ENV{ROOTSYS})

# Find ROOT
find_package(ROOT REQUIRED COMPONENTS Core Hist Tree RIO)

# Create Executable
add_executable( runAnalysis analyzeSimTree.cxx )
target_link_libraries( runAnalysis PRIVATE ROOT::Core ROOT::Hist ROOT::RIO ROOT::Tree ${ROOT_LIBRARIES} )