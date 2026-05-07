cmake_minimum_required(VERSION 3.20)

project(CPPLessons LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

set(WORKING_SOURCES
    01_Introduction/01_Introduction_to_CPP.cpp
    02_DataTypes_Variables/02_DataTypes_Variables.cpp
    02_DataTypes_Variables/scope_const_macros.cpp
    03_Input_Output/03_Input_Output.cpp
    04_Conditional_Statements/04_Conditional_Statements.cpp
    05_Loops_Control_Flow/05_Control_Flow_Loops.cpp
    06_Switch_Statement/06_Switch_Statement.cpp
    07_Operators/07_Operators_Ternary_Bitwise.cpp
    08_Functions/08_Functions_Advanced.cpp
    08_Functions/functions_advanced.cpp
    09_Arrays_Strings/arrays_strings.cpp
    09_Arrays_Strings/vla_pointer_duality.cpp
    10_Pointers_References/pointers_references.cpp
    10_Pointers_References/void_double_fn_ptr.cpp
    11_Memory_Management/memory_layout_runtime.cpp
    11_Memory_Management/memory_management.cpp
    12_OOP_Classes_Objects/classes_objects.cpp
    12_OOP_Classes_Objects/friend_virtual_advanced.cpp
    13_OOP_Encapsulation/encapsulation.cpp
    14_OOP_Inheritance/inheritance.cpp
    15_OOP_Polymorphism/polymorphism.cpp
    16_OOP_Advanced/oop_advanced.cpp
    17_Templates/templates.cpp
    18_STL_Vector_Array/stl_vector_array.cpp
    19_STL_List_Deque/stl_list.cpp
    20_STL_Stack_Queue/stl_stack_queue.cpp
    21_STL_Map_Set/stl_map_set.cpp
    22_STL_UnorderedMap_Set/stl_unordered.cpp
    23_STL_Algorithms/stl_algorithms.cpp
    24_STL_Iterators_Lambdas/stl_iterators_lambdas.cpp
    25_Exception_Handling/exception_handling.cpp
    25_Exception_Handling/exception_patterns.cpp
    26_File_IO_Streams/file_io_streams.cpp
    26_File_IO_Streams/stream_advanced.cpp
    27_Multithreading_Concurrency/concurrency_patterns.cpp
    27_Multithreading_Concurrency/multithreading.cpp
    28_CPP17_Modern_Types/cpp17_modern_types.cpp
    28_CPP17_Modern_Types/modern_types_advanced.cpp
    29_CPP20_Features/concepts_ranges_advanced.cpp
    29_CPP20_Features/cpp20_features.cpp
    30_Design_Patterns_CPP/design_patterns.cpp
    30_Design_Patterns_CPP/patterns_advanced.cpp
    31_Pattern_Printing/pattern_printing.cpp
)

foreach(source IN LISTS WORKING_SOURCES)
    string(REPLACE "/" "_" target ${source})
    string(REPLACE ".cpp" "" target ${target})

    add_executable(${target} ${source})
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
endforeach()

message(STATUS "Enabled lesson targets: ${WORKING_SOURCES}")
