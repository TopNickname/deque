add_executable(my_tests
    main.cpp
    test_deque.cpp
    test_queue.cpp
    test_stack.cpp
    test_list.cpp
    test_algorithms.cpp
    test_edge_cases.cpp
    test_list_tasks.cpp
)

target_link_libraries(my_tests
    PRIVATE
        my_lib
        GTest::gtest
)

target_compile_options(my_tests PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
)

add_test(NAME my_tests COMMAND $<TARGET_FILE:my_tests>)
