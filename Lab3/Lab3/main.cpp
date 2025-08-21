#include <iostream>
#include <functional>
#define _USE_MATH_DEFINES
#include <math.h>

constexpr double EPS = 1e-10, DELTA = 1e-10;
constexpr unsigned int MAX_ITERS = 10000;

double f1(double x) {
	return cos(x)*cosh(x)-1;
}

double f1Prim(double x) {
	return cos(x) * sinh(x) - cosh(x) * sin(x);
}

double f2(double x) {
	return 1.0/x - tan(x);
}

double f2Prim(double x) {
	return -pow((1.0/cos(x)), 2.0) - 1.0/(x*x);
}

double f3(double x) {
	return pow(2.0, -x) + pow(M_E, x) + 2.0*cos(x) - 6.0;
}
double f3Prim(double x) {
	return -2.0 * sin(x) + pow(M_E, x) - log(2.0) / (x*x);
}


int signum(double v) {
	return (v < 0 ? -1 : 1);
}

std::pair<double, unsigned int> bisect(std::function<double(double)> f, double a, double b, unsigned int iterMax=MAX_ITERS, double eps = EPS, double delta = DELTA) {
	double c = a + (b - a) / 2.0;
	unsigned int i = 1;
	while (abs(f(c)) > eps && i < iterMax && abs(b - a) > delta) {
		if (signum(f(a)) != signum(f(c))) {
			b = c;
			c = a + (b - a) / 2.0;
		}
		else if (signum(f(c)) != signum(f(b))) {
			a = c;
			c = a + (b - a) / 2.0;
		}
		else {
			return { 0,0 };
		}
		i++;
	}
	return { c, i };
}
class A {

public:
	void operator()() { std::cout << "XD"; }
};

std::pair<double, unsigned int> newton(std::function<double(double)> f, std::function<double(double)> fPrim, double b, unsigned int iterMax = MAX_ITERS, double eps = EPS) {
	double x = b;
	unsigned int i = 0;
	while (abs(f(x)) > eps && i < iterMax) {
		x -= f(x) / fPrim(x);
		i++;
	}
	return { x, i };
}

std::pair<double, unsigned int> secant(std::function<double(double)> f, double a, double b, unsigned int iterMax = MAX_ITERS, double eps = EPS) {
	double x0 = a - eps;
	double x1 = b + eps;
	unsigned int i = 0;
	while (abs(f(x1)) > eps && i < iterMax) {
		double prev = x1;
		x1 = x1 - f(x1) * (x1 - x0) / (f(x1) - f(x0) + eps);
		x0 = prev;
		i++;
	}
	return { x1, i };
}

std::pair<double, unsigned int> hybrid(std::function<double(double)> f, double a, double b, unsigned int iterMax = MAX_ITERS, double eps = EPS, double delta = DELTA) {
	auto [b_res, b_iters] = bisect(f,a , b, 5);

	auto [s_res, s_iters] = secant(f, b_res, b_res, iterMax - 5);
	
	return { s_res, b_iters+ s_iters };
}

int main() {
	auto [b1_res, b1_iters] = bisect(f1, 3.0 * M_PI / 2.0, 2.0 * M_PI);
	auto [b2_res, b2_iters] = bisect(f2, 0.0, M_PI / 2.0);
	auto [b3_res, b3_iters] = bisect(f3, 1.0, 3.0);

	std::cout << "BISECT\n";
	std::cout << "f1| x = " << b1_res << ", f(x) = " << f1(b1_res) << ", iters = " << b1_iters << "\n";
	std::cout << "f2| x = " << b2_res << ", f(x) = " << f2(b2_res) << ", iters = " << b2_iters << "\n";
	std::cout << "f3| x = " << b3_res << ", f(x) = " << f3(b3_res) << ", iters = " << b3_iters << "\n";

	auto [n1_res, n1_iters] = newton(f1, f1Prim, 1.8 * M_PI);
	auto [n2_res, n2_iters] = newton(f2, f2Prim, M_PI / 3.0);
	auto [n3_res, n3_iters] = newton(f3, f3Prim, 3.0);

	std::cout << "\n\nNEWTON\n";
	std::cout << "f1| x = " << n1_res << ", f(x) = " << f1(n1_res) << ", iters = " << n1_iters << "\n";
	std::cout << "f2| x = " << n2_res << ", f(x) = " << f2(n2_res) << ", iters = " << n2_iters << "\n";
	std::cout << "f3| x = " << n3_res << ", f(x) = " << f3(n3_res) << ", iters = " << n3_iters << "\n";

	auto [s1_res, s1_iters] = secant(f1, 3.0 * M_PI / 2.0, 2.0 * M_PI);
	auto [s2_res, s2_iters] = secant(f2, 0.0, M_PI / 2.0);
	auto [s3_res, s3_iters] = secant(f3, 1.0, 3.0);

	std::cout << "\n\nSECANT\n";
	std::cout << "f1| x = " << s1_res << ", f(x) = " << f1(s1_res) << ", iters = " << s1_iters << "\n";
	std::cout << "f2| x = " << s2_res << ", f(x) = " << f2(s2_res) << ", iters = " << s2_iters << "\n";
	std::cout << "f3| x = " << s3_res << ", f(x) = " << f3(s3_res) << ", iters = " << s3_iters << "\n";

	auto [h1_res, h1_iters] = hybrid(f1, 3.0 * M_PI / 2.0, 2.0 * M_PI);
	auto [h2_res, h2_iters] = hybrid(f2, 0.0, M_PI / 2.0);
	auto [h3_res, h3_iters] = hybrid(f3, 1.0, 3.0);

	std::cout << "\n\HYBRID\n";
	std::cout << "f1| x = " << h1_res << ", f(x) = " << f1(h1_res) << ", iters = " << h1_iters << "\n";
	std::cout << "f2| x = " << h2_res << ", f(x) = " << f2(h2_res) << ", iters = " << h2_iters << "\n";
	std::cout << "f3| x = " << h3_res << ", f(x) = " << f3(h3_res) << ", iters = " << h3_iters << "\n";

	A a;

	a();
}