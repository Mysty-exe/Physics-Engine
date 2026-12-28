#include <iostream>
#include <math/Vector2.h>
#include <math/Vector3.h>

int main()
{
    Vector2 vec = Vector2(0, 0);
    vec += Vector2(134, 354);

    Vector3 v = Vector3(4, 2, 5);

    std::cout << vec << std::endl;
    std::cout << v << std::endl;

    return 0;
}