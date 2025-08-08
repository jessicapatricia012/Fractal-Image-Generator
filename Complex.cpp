#define _CRT_SECURE_NO_WARNINGS
#include "Complex.hpp"

Complex::~Complex() {
}

Complex::Complex() : imag(0.0), real(0.0) {
}

Complex::Complex(const Complex& c) : imag(0.0), real(0.0) {
	real = c.real;
	imag = c.imag;
}

Complex::Complex(double r, double i) : imag(i), real(r) {
}

double& Complex::operator[](const char* index) {
	if (strcmp(index, "real") == 0) {
		return real;
	}
	else if (strcmp(index, "imag") == 0) {
		return imag;
	}
	else {
		cout << "> ERROR: Invalid index...\n";
		exit(1);
	}
}