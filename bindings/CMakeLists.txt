find_package(Python 3 REQUIRED COMPONENTS Interpreter Development)
set(PYBIND11_FINDPYTHON ON)

include(FetchContent)
FetchContent_Declare(
    pybind11
    GIT_REPOSITORY https://github.com/pybind/pybind11.git
    GIT_TAG v2.13.6
)
FetchContent_MakeAvailable(pybind11)

pybind11_add_module(physics_engine
    bindings.cpp
)

add_custom_command(
    TARGET physics_engine
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
    $<TARGET_FILE:physics_engine>
    ${CMAKE_SOURCE_DIR}/python/engine_module
)

target_link_libraries(physics_engine PRIVATE engine math)
target_compile_features(physics_engine PUBLIC cxx_std_17)