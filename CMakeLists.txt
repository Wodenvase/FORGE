cmake_minimum_required(VERSION 3.20)
project(FORGE
    VERSION 0.1.0
    DESCRIPTION "Fast Orchestration & Runtime Graph Engine (C++)"
    LANGUAGES CXX
)

# Force use of system clang
set(CMAKE_CXX_COMPILER /usr/bin/clang++)
set(CMAKE_C_COMPILER /usr/bin/clang)

# C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler-specific flags
if(APPLE)
    # Get the SDK path
    execute_process(
        COMMAND xcrun --show-sdk-path
        OUTPUT_VARIABLE SDKPATH
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )
    
    # Use system headers explicitly
    include_directories(SYSTEM ${SDKPATH}/usr/include/c++/v1)
    include_directories(SYSTEM ${SDKPATH}/usr/include)
    include_directories(SYSTEM /Library/Developer/CommandLineTools/usr/lib/clang/17/include)
    
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -isysroot ${SDKPATH}")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fPIC")
endif()

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Include directories
include_directories(include)
include_directories(src)

# ============================================================================
# Core Library
# ============================================================================

set(FORGE_SOURCES
    src/core/types.cpp
    src/core/tensor.cpp
    src/core/node.cpp
    src/core/builtin_nodes.cpp
    src/core/graph.cpp
    src/compiler/validator.cpp
    src/compiler/optimizer.cpp
    src/compiler/scheduler.cpp
    src/compiler/execution_plan.cpp
    src/runtime/executor.cpp
    src/runtime/parallel_executor.cpp
    src/runtime/memory_manager.cpp
    src/utils/logging.cpp
)

add_library(forge STATIC ${FORGE_SOURCES})

# Enable OpenMP if available
find_package(OpenMP)
if(OpenMP_CXX_FOUND)
    target_link_libraries(forge PUBLIC OpenMP::OpenMP_CXX)
    target_compile_definitions(forge PUBLIC FORGE_HAS_OPENMP)
endif()

# ============================================================================
# Tests
# ============================================================================

add_executable(test_graph tests/unit/test_graph.cpp)
target_link_libraries(test_graph forge)

add_executable(test_node tests/unit/test_node.cpp)
target_link_libraries(test_node forge)

add_executable(test_compiler tests/unit/test_compiler.cpp)
target_link_libraries(test_compiler forge)

add_executable(test_scheduler tests/unit/test_scheduler.cpp)
target_link_libraries(test_scheduler forge)

add_executable(test_rag_pipeline tests/integration/test_rag_pipeline.cpp)
target_link_libraries(test_rag_pipeline forge)

add_executable(test_execution tests/unit/test_execution.cpp)
target_link_libraries(test_execution forge)

enable_testing()
add_test(NAME graph COMMAND test_graph)
add_test(NAME node COMMAND test_node)
add_test(NAME compiler COMMAND test_compiler)
add_test(NAME scheduler COMMAND test_scheduler)
add_test(NAME rag_pipeline COMMAND test_rag_pipeline)
add_test(NAME execution COMMAND test_execution)

# ============================================================================
# Examples
# ============================================================================

add_executable(simple_dag examples/simple_dag.cpp)
target_link_libraries(simple_dag forge)

add_executable(financial_rag examples/financial_rag.cpp)
target_link_libraries(financial_rag forge)

add_executable(execution_example examples/execution_example.cpp)
target_link_libraries(execution_example forge)

add_executable(parallel_example examples/parallel_example.cpp)
target_link_libraries(parallel_example forge)

# ============================================================================
# Installation
# ============================================================================

install(DIRECTORY include/ DESTINATION include)
install(TARGETS forge DESTINATION lib)
