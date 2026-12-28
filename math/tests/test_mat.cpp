#include <iostream>
#include <math/Matrix4.h>
#include <math/Matrix3.h>

int main()
{
    Matrix4 mat = Matrix4(Vector4(8, 6, 3, 6), Vector4(8, 7, 7, 5), Vector4(7, 3, 1, 8), Vector4(9, 1, 1, 2));
    Matrix4 mat1 = Matrix4(Matrix3(Vector3(4, 3, 9), Vector3(5, 5, 5), Vector3(3, 3, 3)), Vector3(3, 1, 4));
    Matrix4 mat2 = Matrix4(Matrix3(Vector3(1, 2, 4), Vector3(5, 5, 6), Vector3(3, 32, 3)), Vector3(1, 1, 4));
    Matrix3 mat3 = Matrix3(Vector3(8, 9, 8), Vector3(4, 5, 7), Vector3(5, 3, 4));
    Vector4 vec = Vector4(1, 3, 4, 1);
    std::cout << mat.inverse() * mat << std::endl;

    return 0;
}