#include "Fractal.hpp"

ofstream& operator<<(ofstream& outfile, Pixel& p) {
	outfile << p["red"] << " "
		<< p["green"] << " "
		<< p["blue"] << " ";

	return outfile;
}

const Complex operator*(const Complex& z, const Complex& c) {
	return Complex((z.real * c.real - z.imag * c.imag), (z.real * c.imag + z.imag * c.real)); //(real, imag)
}

const Complex operator+(const Complex& z, const Complex& c) {
	return Complex((z.real + c.real), (z.imag + c.imag)); //(real, imag)
}

double getMagnitudeSquared(const Complex& z) {
	return (pow(z.real, 2) + pow(z.imag, 2));
}

void saveToPPM(Fractal& f, const char* fn) {
	cout << "> Saving Fractal object to ASCII file...\n";

	ofstream outfile(fn, ios::out);

	outfile << "P3" << endl;

	if (f.type == 'm')
		outfile << "# Image of Mandelbrot Fractal" << endl;
	else if (f.type == 'j')
		outfile << "# Image of Julia Fractal" << endl;
	
	outfile << f.cols << ' ' << f.rows << endl
		<< (cbrt(f.maxIter) - 1) << endl;

	for (unsigned int i = 0; i < f.rows; i++) {
		for (unsigned int j = 0; j < f.cols; j++)
			outfile << f.grid[i][j];
		outfile << endl;
	}
	outfile.close();
}

Pixel convertToPixel(unsigned int color) {
	return Pixel(((color / 64) % 8), ((color / 8) % 8), ((color) % 8)); //(red, green, blue)
}

Fractal testMoveConstructor(unsigned int rows, unsigned int cols, char type) {
	return move(Fractal(rows, cols, type));
}

int main() {
	Fractal m1(768U, 1024U, 'm'), j1(768U, 1024U, 'j'), m2, j2;

	saveToPPM(m1, "mandelbrot.ppm");
	saveToPPM(j1, "julia.ppm");

	m2 = Fractal(m1);
	j2 = testMoveConstructor(600U, 800U, 'j');

	saveToPPM(j2, "julia_2.ppm");

	return 0;
}



