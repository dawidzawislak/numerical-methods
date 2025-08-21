#include <iostream>
#include <fstream>
#include <chrono>

#define SIZE 10000000

float sum(float* t, int p, int q) {
	if (q - p == 0) return t[p];
	if (q - p == 1) return t[p] + t[q];
	
	return sum(t, p, (p + q) / (int)2) + sum(t, ((p + q) / (int)2) + 1, q);
}

float sumIter(float* t) {
	float res = 0.0f;

	for (int i = 0; i < SIZE; ++i) {
		res += t[i];
	}
	return res;
}

float sumKahan(float* t) {
	float sum = 0.0f;
	float err = 0.0f;
	for (int i = 0; i < SIZE; ++i) {
		float y = t[i] - err;
		float temp = sum + y;
		err = (temp - sum) - y;
		sum = temp;
	}
	return sum;
}

float dzetaForward(float s, int n) {
	float res = 0.0f;

	for (int k = 1; k <= n; ++k) {
		res += 1.0f / pow(k, s);
	}

	return res;
}

float dzetaBackward(float s, int n) {
	float res = 0.0f;

	for (int k = n; k >= 0; --k) {
		res += 1.0f / pow(k, s);
	}

	return res;
}

float etaForward(float s, int n) {
	float res = 0.0f;

	for (int k = 1; k <= n; ++k) {
		res += pow(-1.0f, k-1) / pow(k, s);
	}

	return res;
}

float etaBackward(float s, int n) {
	float res = 0.0f;

	for (int k = n; k >= 0; --k) {
		res += pow(-1.0f, k - 1) / pow(k, s);
	}

	return res;
}

double dzetaForward_d(double s, int n) {
	double res = 0.0f;

	for (int k = 1; k <= n; ++k) {
		res += 1.0 / pow(k, s);
	}

	return res;
}

double dzetaBackward_d(double s, int n) {
	double res = 0.0f;

	for (int k = n; k >= 0; --k) {
		res += 1.0 / pow(k, s);
	}

	return res;
}

double etaForward_d(double s, int n) {
	double res = 0.0f;

	for (int k = 1; k <= n; ++k) {
		res += pow(-1.0, k - 1) / pow(k, s);
	}

	return res;
}

double etaBackward_d(double s, int n) {
	double res = 0.0f;

	for (int k = n; k >= 0; --k) {
		res += pow(-1.0, k - 1) / pow(k, s);
	}

	return res;
}

int main() {
	float* tab = new float[SIZE];
	float* tab2 = new float[SIZE];
	float sumRes = 0.0f;
	float ref = 0.53125f * SIZE;
	
	float d = 0.8f / (float)SIZE;
	float ref2 = 0.5f * SIZE;

	std::ofstream file("results.txt");

	for (int i = 0; i < SIZE; ++i) {
		tab[i] = 0.53125f;
		tab2[i] = 0.1f + d * i;
		sumRes += tab[i];
		if (i % 25000 == 0) {
			float stepRef = 0.53125f * (i+1);
			float relErr = abs(stepRef - sumRes) * 100.0f / stepRef;
			std::cout << "[i = " << i << "] Relative err = " << relErr << std::endl;
			file << i << ";" << relErr << std::endl;
		}
	}
	std::cout << std::endl << "____________________________" << std::endl;
	std::cout << "Sum result = " << sumRes << std::endl;
	std::cout << "Ref value = " << ref << std::endl;
	std::cout << "Absolute error = " << abs(ref - sumRes) << std::endl;
	std::cout << "Relative error = " << abs(ref - sumRes) * 100.0f / ref << " %" << std::endl;

	std::cout << std::endl << "____________________________" << std::endl;
	std::cout << std::endl << "RECURSIVE" << std::endl;
	sumRes = sum(tab, 0, SIZE - 1);
	std::cout << "Sum result = " << sumRes << std::endl;
	std::cout << "Ref value = " << ref << std::endl;
	std::cout << "Absolute error = " << abs(ref - sumRes) << std::endl;
	std::cout << "Relative error = " << abs(ref - sumRes) * 100.0f / ref << " %" << std::endl;

	std::cout << std::endl << "RECURSIVE with err" << std::endl;
	sumRes = sum(tab2, 0, SIZE - 1);
	std::cout << "Sum result = " << sumRes << std::endl;
	std::cout << "Ref value = " << ref2 << std::endl;
	std::cout << "Absolute error = " << abs(ref2 - sumRes) << std::endl;
	std::cout << "Relative error = " << abs(ref2 - sumRes) * 100.0f / ref2 << " %" << std::endl;

	float resK = sumKahan(tab);
	std::cout << std::endl << "______________KAHAN______________" << std::endl;
	std::cout << "Sum result = " << resK << std::endl;
	std::cout << "Ref value = " << ref << std::endl;
	std::cout << "Absolute error = " << abs(ref - resK) << std::endl;
	std::cout << "Relative error = " << abs(ref - resK) * 100.0f / ref << " %" << std::endl;


	std::cout << std::endl << "____________________________" << std::endl;
	
	auto start = std::chrono::high_resolution_clock::now();
	float r1 = sumIter(tab);
	auto end = std::chrono::high_resolution_clock::now();
	auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

	std::cout << "Iter time: " << duration.count() << "ms" << std::endl;

	auto start2 = std::chrono::high_resolution_clock::now();
	float r2 = sum(tab, 0, SIZE-1);
	auto end2 = std::chrono::high_resolution_clock::now();
	auto duration2 = std::chrono::duration_cast<std::chrono::milliseconds>(end2 - start2);

	std::cout << "Req time: " << duration2.count() << "ms" << std::endl;

	auto start3 = std::chrono::high_resolution_clock::now();
	float r3 = sumKahan(tab);
	auto end3 = std::chrono::high_resolution_clock::now();
	auto duration3 = std::chrono::duration_cast<std::chrono::milliseconds>(end3 - start3);

	std::cout << "Kahan time: " << duration3.count() << "ms" << std::endl;


	// Task 3
	std::cout << "----------------- TASK 3 ------------------" << std::endl;

	float ss[] = { 2.0f, 3.6667f, 5.0f, 7.2f, 10.0f };
	double ss_d[] = { 2.0, 3.6667, 5.0, 7.2, 10.0 };
	int ns[] = { 50, 100, 200, 500, 1000 };
	std::cout << std::endl << "______________ FLOAT ______________" << std::endl;
	for (const auto& s: ss)
		for (const auto& n : ns) {
			std::cout << "s = " << s << " n = " << n << "dzeta forw = " << dzetaForward(s, n) << " backw = " << dzetaBackward(s, n) << std::endl;
			std::cout << "s = " << s << " n = " << n << "eta forw = " << etaForward(s, n) << " backw = " << etaBackward(s, n) << std::endl;
		}

	std::cout << std::endl << "______________ DOUBLE ______________" << std::endl;
	for (const auto& s : ss_d)
		for (const auto& n : ns) {
			std::cout << "s = " << s << " n = " << n << "dzeta forw = " << dzetaForward_d(s, n) << " backw = " << dzetaBackward_d(s, n) << std::endl;
			std::cout << "s = " << s << " n = " << n << "eta forw = " << etaForward_d(s, n) << " backw = " << etaBackward_d(s, n) << std::endl;
		}



	file.close();
	delete[] tab;
}