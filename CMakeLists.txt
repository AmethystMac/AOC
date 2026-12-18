# CMake configuration
cmake_minimum_required(VERSION 3.10)
project(CPP)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Add the Utility directory as a source
add_subdirectory(Utility)

# Add the executable
add_executable(test test.cpp)

# Link the Utility library
target_link_libraries(test PRIVATE UtilityLibrary)

# Optional threading: configure with `cmake -DENABLE_THREADING=ON ..` then `make`
option(ENABLE_THREADING "Link pthread and define ENABLE_THREADING for test" OFF)
if(ENABLE_THREADING)
    set(THREADS_PREFER_PTHREAD_FLAG ON)
    find_package(Threads REQUIRED)
    target_link_libraries(test PRIVATE Threads::Threads)
    target_compile_definitions(test PRIVATE ENABLE_THREADING)
endif()