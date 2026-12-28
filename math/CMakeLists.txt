add_library(math STATIC
    src/Vector2.cpp
    src/Vector3.cpp
    src/Vector4.cpp
    src/Matrix3.cpp
    src/Matrix4.cpp
    src/Quaternion.cpp
)

target_include_directories(math PUBLIC include)

target_compile_features(math PUBLIC cxx_std_17)

enable_testing()

add_executable(test_vec tests/test_vec.cpp)
target_link_libraries(test_vec PRIVATE math)

add_executable(test_mat tests/test_mat.cpp)
target_link_libraries(test_mat PRIVATE math)

add_executable(test_quat tests/test_quat.cpp)
target_link_libraries(test_quat PRIVATE math)
