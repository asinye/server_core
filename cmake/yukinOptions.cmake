#集中管理多个目标共用的编译配置,例如一些编译警告之类的
add_library(yukin_options INTERFACE)
target_compile_options(yukin_options INTERFACE
  #gnu与Clang通用
  $<$<OR:$<CXX_COMPILER_ID:GNU>,$<CXX_COMPILER_ID:Clang>>:
  -Wall
  -Wextra 
  -Wpedantic
  -fno-strict-aliasing #禁止编译器基于严格别名规则进行优化
  >
)
#生成位置无关的代码
target_compile_options(yukin_options INTERFACE 
 $<$<AND:$<PLATFORM_ID:Linux>,$<OR:$<CXX_COMPILER_ID:GNU>,$<CXX_COMPILER_ID:Clang>>>:
    -fPIC
 >
)

target_link_options(yukin_options INTERFACE 
 $<$<AND:$<PLATFORM_ID:Linux>,$<OR:$<CXX_COMPILER_ID:GNU>,$<CXX_COMPILER_ID:Clang>>>:
    -rdynamic #让链接器把可执行文件中的全局符号表加入动态符号表
 >
)
# 命名污染
target_compile_definitions(yukin_options INTERFACE 
 $<$<CONFIG:Debug>:YUKIN_DEBUG>
)

target_compile_options(yukin_options INTERFACE
 $<$<CONFIG:Debug>:-O0>
 $<$<CONFIG:Debug>:-g3>
 $<$<CONFIG:Debug>:-ggdb>
)

# 共用选项
target_compile_options(yukin_options INTERFACE
 $<$<CONFIG:Release>:-DNDEBUG>
 $<$<CONFIG:Release>:-O2>
 $<$<CONFIG:Release>:-fno-omit-frame-pointer>

 $<$<CONFIG:RelwithDebInfo>:-DNDEBUG>
 $<$<CONFIG:RelwithDebInfo>:-O2>
 $<$<CONFIG:RelwithDebInfo>:-g>
 $<$<CONFIG:RelwithDebInfo>:-fno-omit-frame-pointer>
)

option(ENABLE_COVERAGE "Enable code coverage instrumentation" OFF)
if(ENABLE_COVERAGE)
    target_compile_options(yukin_options INTERFACE
    $<$<CONFIG:Debug>:--coverage>
)
    target_link_options(yukin_options INTERFACE
    $<$<CONFIG:Debug>:--coverage>
)
endif()