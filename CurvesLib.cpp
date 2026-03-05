#pragma once
#include "CurvesLib.h"
#include <random>

namespace CurvesLib
{
	std::vector<std::shared_ptr<Curve>> generateCurves() {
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
		return curves;
	}

	void printCurves(std::vector<std::shared_ptr<Curve>>& curves, const double t) {
		MyVector3D point(0, 0, 0);
		for (const auto& curve : curves)
		{
			std::cout << curve->get_type() << ". ";

			point = curve->get_point(t);
			std::cout << "Point:(" << point.x << ", " << point.y << ", " << point.z << "). ";

			point = curve->get_derivative(t);
			std::cout << "Derivative:(" << point.x << ", " << point.y << ", " << point.z << ")." << std::endl;
		}
	}

	std::vector<std::shared_ptr<Circle>> getCircles(std::vector<std::shared_ptr<Curve>>& curves) {
		std::vector<std::shared_ptr<Circle>> circles;
		for (const auto& curve : curves) {
			// Cast curve to Circle. If it works, add new pointer to this Circle in vector.
			std::shared_ptr<Circle> circle = std::dynamic_pointer_cast<Circle>(curve);
			if (circle != nullptr)
				circles.push_back(circle);
		}
		return circles;
	}
}
