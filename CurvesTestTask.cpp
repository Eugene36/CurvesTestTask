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
	// 2. Populate a container
	std::vector<std::shared_ptr<Curve>> curves;	
	curves = CurvesLib::generateCurves();

	std::cout << std::endl;

	// 3. Print points and derivatives
	std::cout << "Points and derivatives in PI/4:" << std::endl;
	double t = M_PI_4;
	CurvesLib::printCurves(curves,t);

	std::cout << std::endl;

	// 4. Vector of Circles
	std::vector<std::shared_ptr<Circle>> circles = CurvesLib::getCircles(curves);
	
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
	
	// 6. Sum of radii + print to see if it sort works well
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