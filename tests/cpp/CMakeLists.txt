add_executable(pyboardx_core_tests
    test_compiler.cpp
)

target_link_libraries(pyboardx_core_tests PRIVATE PyBoardX::core)
target_compile_features(pyboardx_core_tests PRIVATE cxx_std_20)

add_test(NAME pyboardx_core_tests COMMAND pyboardx_core_tests)
