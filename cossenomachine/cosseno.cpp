#include <iostream>
#include <cmath>

int main() {
    double u1;
    std::cout << "Enter a value for u1: ";
    std::cin >> u1;
    double u2;
    std::cout << "Enter a value for u2: ";
    std::cin >> u2;
    double u3;
    std::cout << "Enter a value for u3: ";
    std::cin >> u3;
    double v1;
    std::cout << "Enter a value for v1: ";
    std::cin >> v1;
    double v2;
    std::cout << "Enter a value for v2: ";
    std::cin >> v2;
    double v3;
    std::cout << "Enter a value for v3: ";
    std::cin >> v3;

    double dot_product = u1 * v1 + u2 * v2 + u3 * v3;

    double magnitude_u = std::sqrt(u1 * u1 + u2 * u2 + u3 * u3);
    double magnitude_v = std::sqrt(v1 * v1 + v2 * v2 + v3 * v3);

    double cosine_angle = dot_product / (magnitude_u * magnitude_v);

    std::cout << "The cosine of the angle between the vectors is: " << cosine_angle << std::endl;

    return 0;
}