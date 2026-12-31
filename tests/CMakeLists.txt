# One test program per header, in folders that mirror include/dsa/.
set(DSA_TESTS
  linear/SinglyLinkedList
  linear/DoublyLinkedList
  linear/CircularLinkedList
  linear/Stack
  linear/Queue
  nonlinear/BinarySearchTree
  nonlinear/Graph
  math/Matrix
  math/SparseMatrix
  math/Polynomial
)

foreach(path IN LISTS DSA_TESTS)
  get_filename_component(name ${path} NAME)
  add_executable(${name}Test ${path}Test.cpp)
  target_include_directories(${name}Test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
  target_link_libraries(${name}Test PRIVATE dsa::dsa dsa_warnings)
  add_test(NAME ${path} COMMAND ${name}Test)
endforeach()
