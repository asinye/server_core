file(GLOB YUKIN_TEST_SOURCE CONFIGURATION_DEPENDS
"${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
"${CMAKE_CURRENT_SOURCE_DIR}/*.cc"
"${CMAKE_CURRENT_SOURCE_DIR}/*.cxx"
)

list(SORT YUKIN_TEST_SOURCE)

find_package(Threads REQUIRED)

set(YUKIN_TEST_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/bin/tests")

foreach(TEST_SOURCE IN LISTS YUKIN_TEST_SOURCE)
    message(STATUS "===========${TEST_SOURCE}")
    # 从路径里面取得文件名并消除后缀
    get_filename_component(TEST_NAME "${TEST_SOURCE}" NAME_WE)
    message(STATUS "+++++++++++${TEST_NAME}")    

    add_executable("${TEST_NAME}" "${TEST_SOURCE}")
    target_link_libraries("${TEST_NAME}" PRIVATE yukin Threads::Threads)
    set_target_properties("${TEST_NAME}" PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${YUKIN_TEST_OUTPUT_DIRECTORY}"
    )
    # 实现多配置器共用一个目录
    foreach(CONFIG IN LISTS CMAKE_CONFIGURATION_TYPES)
        string(TOUPPER "${CONFIG}" CONFIG_UPPER)
        set_target_properties("${TEST_NAME}" PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY_${CONFIG_UPPER} "${YUKIN_TEST_OUTPUT_DIRECTORY}"
        )
    endforeach()
    add_test(NAME "${TEST_NAME}" COMMAND "${TEST_NAME}")
endforeach()

add_subdirectory(inner_tests)