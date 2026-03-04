#include "CurvesLib.h"
#include <iostream>

using namespace CurvesLib;

int main()
{
	Circle circle(3);
	Helix helix(3, 5);
	Ellipse ellipse(4, 5);
	
	MyVector3D circle_point = circle.get_point(M_PI / 4.0);
	MyVector3D helix_point = helix.get_point(0.0);
	MyVector3D ellipse_point = ellipse.get_point(M_PI / 4.0);

	MyVector3D circle_der = circle.get_derivative(M_PI / 4.0);
	MyVector3D helix_der = helix.get_derivative(M_PI / 4.0);
	MyVector3D ellipse_der = ellipse.get_derivative(M_PI / 4.0);
	
	std::cout << "Circle point:" << std::endl;
	std::cout << "( " << circle_point.x << ", " << circle_point.y << ", " << circle_point.z << " )" << std::endl;
	std::cout << "Circle derivative:" << std::endl;
	std::cout << "( " << circle_der.x << ", " << circle_der.y << ", " << circle_der.z << " )" << std::endl << std::endl;

	std::cout << "Helix point:" << std::endl;
	std::cout << "( " << helix_point.x << ", " << helix_point.y << ", " << helix_point.z << " )" << std::endl;
	std::cout << "Helix derivative:" << std::endl;
	std::cout << "( " << helix_der.x << ", " << helix_der.y << ", " << helix_der.z << " )" << std::endl << std::endl;

	std::cout << "Ellipse point:" << std::endl;
	std::cout << "( " << ellipse_point.x << ", " << ellipse_point.y << ", " << ellipse_point.z << " )" << std::endl;
	std::cout << "Ellipse derivative:" << std::endl;
	std::cout << "( " << ellipse_der.x << ", " << ellipse_der.y << ", " << ellipse_der.z << " )" << std::endl << std::endl;

	std::cin.get();// don't close console

	return 0;
}