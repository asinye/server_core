cmake_minimum_required(VERSION 3.25)
#指定使用哪个编译器版本
set(CMAKE_C_COMPILER "/usr/bin/gcc" CACHE FILEPATH "C compiler" FORCE)
set(CMAKE_CXX_COMPILER "/usr/bin/g++" CACHE FILEPATH "C++ compiler" FORCE)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

project(yukin VERSION 0.1.0 LANGUAGES C CXX)
#把文件做成第三方库需要使用
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
#提供编译选项，别人就可以选择性编译文件，而不用全部编译
option(YUKIN_BUILD_EXAMPLES "Build examples" ON)
option(YUKIN_BUILD_TESTS    "Build tests"    ON)
option(YUKIN_BUILD_TOOLS    "Build tools"    ON)
#没有使用--config等单配置生成器，没有指定构建类型，就会默认使用build
if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Choose the type of build." FORCE)
endif()
set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS Debug Release RelwithDebInfo MinSizeRel)
#打印当前构建类型
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")

cmake_host_system_information(RESULT CPU_NUMS QUERY NUMBER_OF_LOGICAL_CORES)
message(STATUS "CPU_NUMS on current server is: ${CPU_NUMS}")
math(EXPR JOBS "${CPU_NUMS}+${CPU_NUMS}/2")
set(CMAKE_BUILD_PARALLEL_LEVEL ${JOBS} CACHE STRING "并行编译数")
message(STATUS "Compiler default work jobs: ${CMAKE_BUILD_PARALLEL_LEVEL}")
# 文件目录组织 
include(cmake/yukinOptions.cmake)
add_subdirectory(yukin)
if(YUKIN_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
if(YUKIN_BUILD_TOOLS)
    add_subdirectory(tools)
endif()