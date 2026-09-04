add_library(engine STATIC
    src/body.cpp
    src/integrator.cpp
    src/integrators/explicit_euler.cpp
    src/integrators/symplectic_euler.cpp
    src/integrators/velocity_verlet.cpp
    src/integrators/rk4.cpp
)

target_include_directories(engine PUBLIC include)

target_compile_features(engine PUBLIC cxx_std_17)

enable_testing()

add_executable(test_engine tests/test_engine.cpp)
target_link_libraries(engine PUBLIC math)
target_link_libraries(test_engine PRIVATE engine)
