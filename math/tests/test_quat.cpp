#include <iostream>
#include <math/Quaternion.h>

int main()
{
    Quaternion q1 = Quaternion(4, 8, 3, 4);
    Quaternion q2 = Quaternion(5, 3, 5, 8);
    std::cout << q1.toMatrix() << std::endl;

    return 0;
}