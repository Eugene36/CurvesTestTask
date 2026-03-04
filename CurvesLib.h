#pragma once
#define _USE_MATH_DEFINES
#include <iostream>

namespace CurvesLib
{
	// Simply just a 3 double numbers, no other logic
	struct MyVector3D
	{
		double x, y, z;
		
		explicit MyVector3D(double x, double y, double z) : x(x), y(y), z(z) {};
	};

	class Curve {
	public:

		virtual MyVector3D get_point(double t) const = 0;

		virtual MyVector3D get_derivative(double t) const = 0;

		virtual ~Curve() = default;
	};

	class Helix : Curve {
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
		}	

		MyVector3D get_point(double t) const override {
			return MyVector3D(radius * cos(t), radius * sin(t), t * step / (2.0 * M_PI));
		}

		MyVector3D get_derivative(double t) const override {
			return MyVector3D(-radius * sin(t), radius * cos(t), step / (2.0 * M_PI));
		}
	};

	class Ellipse : Curve {
	private:

		double radiusX;
		double radiusY;

	public:

		Ellipse(double r1, double r2) {
			if(r1 <= 0.0 || r2 <= 0.0)
				throw std::invalid_argument("Ellipse's radii must be positive");
			radiusX = r1;
			radiusY = r2;
		}

		MyVector3D get_point(double t) const override {
			return MyVector3D(radiusX * cos(t), radiusY * sin(t), 0.0);
		}

		MyVector3D get_derivative(double t) const override {
			return MyVector3D(-radiusX * sin(t), radiusY * cos(t), 0.0);
		}
	};

	class Circle : Curve {
	private:

		double radius;

	public:

		Circle(double rad) {
			if (rad <= 0.0)
				throw std::invalid_argument("Circle's radius must be positive");
			radius = rad;
		}

		MyVector3D get_point(double t) const override {
			return MyVector3D(radius * cos(t), radius * sin(t), 0);
		}

		MyVector3D get_derivative(double t) const override {
			return MyVector3D(-radius * sin(t), radius * cos(t), 0);
		}
	};
}