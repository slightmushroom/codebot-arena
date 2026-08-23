add_executable(codebot_tests test_main.cpp)
target_link_libraries(codebot_tests PRIVATE codebot_core)
add_test(NAME codebot_tests COMMAND codebot_tests)
