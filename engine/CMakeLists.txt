add_library(engine STATIC
    src/simulation.cpp
    src/body.cpp
    src/transform.cpp
    src/integrators/explicit_euler.cpp
    src/integrators/symplectic_euler.cpp
    src/integrators/velocity_verlet.cpp
    src/integrators/rk4.cpp
    src/force_generators/gravity_force.cpp
    src/force_generators/drag_force.cpp
    src/force_generators/spring_force.cpp
)

target_include_directories(engine PUBLIC include)

target_compile_features(engine PUBLIC cxx_std_17)

enable_testing()

add_executable(test_engine tests/test_engine.cpp)
target_link_libraries(engine PUBLIC math)
target_link_libraries(test_engine PRIVATE engine)
