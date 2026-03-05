#pragma once
#define _USE_MATH_DEFINES
#include <iostream>
#include <vector>

namespace CurvesLib
{
	// Simply just a 3 double numbers, no other logic
	struct MyVector3D
	{
		double x, y, z;
		
		explicit MyVector3D(double v1, double v2, double v3) : x(v1), y(v2), z(v3) {};
	};

	class Curve {
	public:

		virtual MyVector3D get_point(double t) const = 0;

		virtual MyVector3D get_derivative(double t) const = 0;

		virtual std::string get_type() const = 0;

		virtual ~Curve() = default;
	};

	class Helix : public Curve {
	private:

		double radius;
		double step;

	public:

		Helix(double r, double s) {
			if (r <= 0.0)
				throw std::invalid_argument("Helix's radius must be positive");
			if (s <= 0.0)
				throw std::invalid_argument("Helix's step must be positive");
			radius = r;
			step = s;
			std::cout << "New Helix with radius - " << radius << " and step - " << step << std::endl;
		}	

		MyVector3D get_point(double t) const override {
			return MyVector3D(radius * cos(t), radius * sin(t), t * step / (2.0 * M_PI));
		}

		MyVector3D get_derivative(double t) const override {
			return MyVector3D(-radius * sin(t), radius * cos(t), step / (2.0 * M_PI));
		}

		std::string get_type() const override {
			return "Helix";
		}
	};

	class Ellipse : public Curve {
	private:

		double radiusX;
		double radiusY;

	public:

		Ellipse(double r1, double r2) {
			if(r1 <= 0.0 || r2 <= 0.0)
				throw std::invalid_argument("Ellipse's radii must be positive");
			radiusX = r1;
			radiusY = r2;
			std::cout << "New Ellipse with radiusX - " << radiusX << " and radiusY - " << radiusY << std::endl;
		}

		MyVector3D get_point(double t) const override {
			return MyVector3D(radiusX * cos(t), radiusY * sin(t), 0.0);
		}

		MyVector3D get_derivative(double t) const override {
			return MyVector3D(-radiusX * sin(t), radiusY * cos(t), 0.0);
		}

		std::string get_type() const override {
			return "Ellipse";
		}
	};

	class Circle : public Curve {
	private:

		double radius;

	public:

		Circle(double rad) {
			if (rad <= 0.0)
				throw std::invalid_argument("Circle's radius must be positive");
			radius = rad;
			std::cout << "New Circle with radius - " << radius << std::endl; // Also helps to look for copies
		}

		MyVector3D get_point(double t) const override {
			return MyVector3D(radius * cos(t), radius * sin(t), 0);
		}

		MyVector3D get_derivative(double t) const override {
			return MyVector3D(-radius * sin(t), radius * cos(t), 0);
		}

		double get_radius() const {
			return radius;
		}

		std::string get_type() const override {
			return "Circle";
		}
	};

	std::vector<std::shared_ptr<Curve>> generateCurves();

	void printCurves(std::vector<std::shared_ptr<Curve>>& curves, double t);

	std::vector<std::shared_ptr<Circle>> getCircles(std::vector<std::shared_ptr<Curve>>& curves);
};