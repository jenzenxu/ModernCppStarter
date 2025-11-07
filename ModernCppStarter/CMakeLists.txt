cmake_minimum_required(VERSION 3.14)
project(Dictionary VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Project options
option(Dictionary_BUILD_EXAMPLES "Build examples" ON)
option(Dictionary_BUILD_TESTS "Build tests" ON)

# Add library
add_library(dictionary
  include/dictionary/dictionary.hpp
  include/dictionary/hash_table.hpp
  include/dictionary/iterator.hpp
  include/dictionary/traits.hpp
  src/dictionary.cpp
)

target_include_directories(dictionary
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Add alias for nicer usage
add_library(Dictionary::dictionary ALIAS dictionary)

# Add executable
add_executable(dictionary_main src/main.cpp)
target_link_libraries(dictionary_main PRIVATE dictionary)

# Add examples if enabled
if(Dictionary_BUILD_EXAMPLES)
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/examples/example_usage.cpp")
    add_executable(example examples/example_usage.cpp)
    target_link_libraries(example PRIVATE dictionary)
    message(STATUS "Examples enabled")
  else()
    message(WARNING "Examples directory or file not found, skipping examples")
  endif()
endif()

# Add tests if enabled - with file existence checks
if(Dictionary_BUILD_TESTS)
  # Check if test files exist
  set(TEST_DICT_FILE "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_dictionary.cpp")
  set(TEST_HASH_FILE "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_hash_table.cpp")
  
  if(EXISTS "${TEST_DICT_FILE}" AND EXISTS "${TEST_HASH_FILE}")
    message(STATUS "Building tests")
    
    # Simple test executable 1
    add_executable(test_dictionary tests/test_dictionary.cpp)
    target_link_libraries(test_dictionary PRIVATE dictionary)
    
    # Simple test executable 2
    add_executable(test_hash_table tests/test_hash_table.cpp)
    target_link_libraries(test_hash_table PRIVATE dictionary)
    
    # Add custom test targets that will just run the executables
    add_custom_target(run_test_dictionary COMMAND test_dictionary)
    add_custom_target(run_test_hash_table COMMAND test_hash_table)
    
    message(STATUS "Tests configured successfully")
  else()
    message(WARNING "Test files not found, skipping tests. Create tests/test_dictionary.cpp and tests/test_hash_table.cpp")
  endif()
endif()

# Simple installation
install(TARGETS dictionary
  LIBRARY DESTINATION lib
  ARCHIVE DESTINATION lib
  RUNTIME DESTINATION bin
  INCLUDES DESTINATION include
)

install(DIRECTORY include/ DESTINATION include)

# Print configuration summary
message(STATUS "")
message(STATUS "Dictionary Project Configuration:")
message(STATUS "  Build examples: ${Dictionary_BUILD_EXAMPLES}")
message(STATUS "  Build tests: ${Dictionary_BUILD_TESTS}")
message(STATUS "  C++ standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "")