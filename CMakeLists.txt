cmake_minimum_required(VERSION 3.20)

project(PyBoardX
    VERSION 0.1.0
    DESCRIPTION "Python-like IoT compiler framework for Arduino-family targets"
    LANGUAGES CXX
)

option(PYBOARDX_BUILD_TESTS "Build PyBoardX unit tests" ON)
option(PYBOARDX_BUILD_PYTHON "Build pybind11 Python extension" ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(core)

if(PYBOARDX_BUILD_PYTHON)
    add_subdirectory(bindings/python)
endif()

if(PYBOARDX_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests/cpp)
endif()
