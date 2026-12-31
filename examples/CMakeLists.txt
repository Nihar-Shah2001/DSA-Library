add_executable(demo demo.cpp)
target_link_libraries(demo PRIVATE dsa::dsa dsa_warnings)

# Run with the tests, so that CI notices if the demo breaks.
add_test(NAME demo COMMAND demo)
