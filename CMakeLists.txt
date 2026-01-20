cmake_minimum_required(VERSION 3.16)
project(cpp_concurrency_2_1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

add_library(common INTERFACE)
target_include_directories(common INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

define_property(TARGET PROPERTY WARNINGS_IN_PLACE)

function(add_example name file)
  add_executable(${name} ${file})
  target_link_libraries(${name} PRIVATE common Threads::Threads)
  if (MSVC)
    target_compile_options(${name} PRIVATE /W4)
  else()
    target_compile_options(${name} PRIVATE -Wall -Wextra -Wpedantic)
  endif()
endfunction()

add_example(ex_2_1_0_simple_function src/ex_2_1_0_simple_function.cpp)
add_example(ex_2_1_1_functor src/ex_2_1_1_functor.cpp)
add_example(ex_2_1_1b_vexing_parse src/ex_2_1_1b_vexing_parse.cpp)
add_example(ex_2_1_1c_lambda src/ex_2_1_1c_lambda.cpp)
add_example(ex_2_1_1d_oops_detach src/ex_2_1_1d_oops_detach.cpp)
add_example(ex_2_1_2_join src/ex_2_1_2_join.cpp)
add_example(ex_2_1_3_try_catch_join src/ex_2_1_3_try_catch_join.cpp)
add_example(ex_2_1_3b_thread_guard src/ex_2_1_3b_thread_guard.cpp)
add_example(ex_2_1_4_detach_background src/ex_2_1_4_detach_background.cpp)
add_example(ex_2_1_4b_edit_document src/ex_2_1_4b_edit_document.cpp)
