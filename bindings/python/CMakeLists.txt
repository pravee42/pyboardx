find_package(Python COMPONENTS Interpreter Development.Module QUIET)
find_package(pybind11 CONFIG QUIET)

if(NOT Python_FOUND OR NOT pybind11_FOUND)
    message(WARNING "Python or pybind11 was not found; skipping pyboardx_native extension")
    return()
endif()

pybind11_add_module(pyboardx_native MODULE bindings.cpp)

target_link_libraries(pyboardx_native PRIVATE PyBoardX::core)
target_compile_features(pyboardx_native PRIVATE cxx_std_20)

set_target_properties(pyboardx_native PROPERTIES
    OUTPUT_NAME "_pyboardx_native"
    LIBRARY_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/python/pyboardx"
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/python/pyboardx"
)
