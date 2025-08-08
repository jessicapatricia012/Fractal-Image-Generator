#define _CRT_SECURE_NO_WARNINGS
#include "Pixel.hpp"

Pixel::~Pixel() {
}

const unsigned int& Pixel::operator[](const char* index) {
	if (strcmp(index, "red") == 0) {
		return red;
	}
	else if (strcmp(index, "green") == 0) {
		return green;
	}
	else if (strcmp(index, "blue") == 0) {
		return blue;
	}
	else {
		cout << "> ERROR: Invalid index...\n";
		exit(1);
	}
}

Pixel::Pixel() : red(0), green(0), blue(0) {
}

Pixel::Pixel(const Pixel& p) : red(0), green(0), blue(0) {
	red = p.red;
	green = p.green;
	blue = p.blue;
}

Pixel::Pixel(unsigned int r, unsigned int g, unsigned int b) :red(r), green(g), blue(b) {
}
