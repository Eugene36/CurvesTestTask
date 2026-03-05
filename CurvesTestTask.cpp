#include "CurvesLib.h"
#include <iostream>
#include <vector>
#include <random>
#include <typeinfo>
#include <algorithm>

// 1. Support 3d curves
using namespace CurvesLib;

int main()
{
	// Random seed
	std::random_device rd;
	std::mt19937 gen(rd());

	// Distributions
	std::uniform_int_distribution<> typeDist(0, 2); // for random type
	std::uniform_int_distribution<> countDist(3, 25); // for number of curves
	std::uniform_real_distribution<> paramDist(0.1, 10); // for parameters like radii and step

	std::vector<std::shared_ptr<Curve>> curves;

	int count = countDist(gen);
	int type;

	// 2. Populate a container
	// Add one of each type to make sure there is at least one Circle, one Ellipse, and one Helix
	curves.push_back(std::make_shared<Circle>(paramDist(gen)));
	curves.push_back(std::make_shared<Ellipse>(paramDist(gen), paramDist(gen)));
	curves.push_back(std::make_shared<Helix>(paramDist(gen), paramDist(gen)));

	for (int i = 0; i < count - 3; i++)
	{
		type = typeDist(gen);
		switch (type)
		{
		case 0:
			curves.push_back(std::make_shared<Circle>(paramDist(gen)));
			break;
		case 1:
			curves.push_back(std::make_shared<Ellipse>(paramDist(gen), paramDist(gen)));
			break;
		case 2:
			curves.push_back(std::make_shared<Helix>(paramDist(gen), paramDist(gen)));
			break;
		default:
			break;
		}
	}

	std::cout << std::endl;

	// 3. Print points and derivatives
	std::cout << "Points and derivatives in PI/4:" << std::endl;

	const double t = M_PI_4;
	MyVector3D point(0, 0, 0);
	for (const auto & curve : curves)
	{	
		std::cout << curve->get_type() << ". ";

		point = curve->get_point(t);
		std::cout << "Point:(" << point.x << ", " << point.y << ", " << point.z << "). ";

		point = curve->get_derivative(t);
		std::cout << "Derivative:(" << point.x << ", " << point.y << ", " << point.z << ")." << std::endl;
	}

	std::cout << std::endl;

	// 4. Vector of Circles
	std::vector<std::shared_ptr<Circle>> circles;
	for (const auto & curve : curves) {		
		// Cast curve to Circle. If it works, add new pointer to this Circle in vector.
		std::shared_ptr<Circle> circle = std::dynamic_pointer_cast<Circle>(curve);
		if (circle != nullptr)
			circles.push_back(circle);
	}
	// 4.1 Print this circles to see if it works fine
	std::cout << "Second vector of circles:" << std::endl;
	for (const auto& circle : circles)
	{
		std::cout << circle->get_type() << " with radius " << circle->get_radius() << "." << std::endl;		
	}

	std::cout << std::endl;

	// 5. Sort
	std::sort(circles.begin(), circles.end(), [](std::shared_ptr<Circle> circle1, std::shared_ptr<Circle> circle2) {
		return circle1->get_radius() < circle2->get_radius();
		});
	
	// 5.1 Print again to see if it sorted right + 6. Sum their radii
	std::cout << "Second vector of circles sorted:" << std::endl;
	double sum = 0.0;
	for (const auto& circle : circles)
	{
		double radius = circle->get_radius();
		std::cout << circle->get_type() << " with radius " << radius << "." << std::endl;
		sum += radius;
	}
	std::cout << "Radii sum:" << sum << std::endl;

	// * For sum could use cool things like reduce or for-each, but if i loop through circles to print them why not count the sum too

	std::cin.get();// don't close console

	return 0;
}