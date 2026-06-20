add_library(pyboardx_core STATIC
    src/diagnostics/Diagnostic.cpp
    src/ir/IR.cpp
    src/parser/Parser.cpp
    src/targets/ArduinoGenerator.cpp
    src/targets/Esp32Generator.cpp
    src/targets/GeneratorFactory.cpp
)

add_library(PyBoardX::core ALIAS pyboardx_core)

target_include_directories(pyboardx_core
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_features(pyboardx_core PUBLIC cxx_std_20)

if(MSVC)
    target_compile_options(pyboardx_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(pyboardx_core PRIVATE -Wall -Wextra -Wpedantic)
endif()
