# CMakeLists.txt для тестов

# Тесты для Array
add_executable(array_test array_test.cpp ../Array.h)
target_link_libraries(array_test GTest::gtest GTest::gtest_main)

# Тесты для SinglyLinkedList
add_executable(slist_test slist_test.cpp ../SinglyLinkedList.h)
target_link_libraries(slist_test GTest::gtest GTest::gtest_main)

# Тесты для DoublyLinkedList
add_executable(dlist_test dlist_test.cpp ../DoublyLinkedList.h)
target_link_libraries(dlist_test GTest::gtest GTest::gtest_main)

# Тесты для Queue
add_executable(queue_test queue_test.cpp ../Queue.h)
target_link_libraries(queue_test GTest::gtest GTest::gtest_main)

# Тесты для Stack
add_executable(stack_test stack_test.cpp ../Stack.h)
target_link_libraries(stack_test GTest::gtest GTest::gtest_main)

# Тесты для BinarySearchTree
add_executable(tree_test tree_test.cpp ../tree.h)
target_link_libraries(tree_test GTest::gtest GTest::gtest_main)

# Тесты для HashTable
add_executable(hash_test hash_test.cpp ../hash.h)
target_link_libraries(hash_test GTest::gtest GTest::gtest_main)

# Общий тестовый исполняемый файл
add_executable(runAllTests
    array_test.cpp
    slist_test.cpp
    dlist_test.cpp
    queue_test.cpp
    stack_test.cpp
    tree_test.cpp
    hash_test.cpp
    ../Array.h
    ../SinglyLinkedList.h
    ../DoublyLinkedList.h
    ../Queue.h
    ../Stack.h
    ../tree.h
    ../hash.h
)
target_link_libraries(runAllTests GTest::gtest GTest::gtest_main)
