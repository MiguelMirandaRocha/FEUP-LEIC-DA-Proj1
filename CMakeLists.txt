cmake_minimum_required(VERSION 3.10)

project(ScientificConferenceOrganizationTool)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_executable(myProg
    main.cpp
    src/CommandLineInterface.cpp
    src/ReviewerAssignmentSolver.cpp
    src/DataParser.cpp
    src/OutputWriter.cpp
)

target_include_directories(myProg PRIVATE include)