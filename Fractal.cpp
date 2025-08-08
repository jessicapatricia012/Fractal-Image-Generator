#include "Fractal.hpp"

unsigned int Fractal::determinePixelColor(Complex z, Complex c) {
	double lengthSquared;
	unsigned int iter = 0;
	while (iter < maxIter) {
		iter = iter + 1;
		z = z * z;
		z = z + c;
		lengthSquared = getMagnitudeSquared(z);
		if (lengthSquared > 4.0)
			return iter;
	}
	return maxIter;
}

void Fractal::makeJuliaFractal() {
	cout << "> Now creating the Julia patterns...\n";

	Complex z, C;
	double step_height = 4.0 / (double)rows;
	double step_width = 4.0 / (double)cols;

	for (unsigned int j = 0; j < rows; j++) {
		for (unsigned k = 0; k < cols; k++) {
			z["imag"] = ((double)k * step_width) - 2.0;
			z["real"] = ((double)j * step_height) - 2.0;
			C["real"] = -0.8;
			C["imag"] = 0.156;
			unsigned int color = determinePixelColor(z, C);
			grid[j][k] = convertToPixel(color);
		}
	}
}

void Fractal::makeMandelbrotFractal() {
	cout << "> Now creating the Mandelbrot patterns...\n";

	Complex Z, c;
	double step_height = 4.0 / (double)rows;
	double step_width = 4.0 / (double)cols;

	for (unsigned int j = 0; j < rows; j++) {
		for (unsigned k = 0; k < cols; k++) {
			Z["imag"] = 0.0;
			Z["real"] = 0.0;
			c["real"] = ((double)j * step_height) - 2.0;
			c["imag"] = ((double)k * step_width) - 2.0;
			unsigned int color = determinePixelColor(Z, c);
			grid[j][k] = convertToPixel(color);
		}
	}
}

Fractal::~Fractal() {
	cout << "> Destructor called ...\n";

	for (unsigned int i = 0; i < rows; i++) {
		delete[] grid[i];
		grid[i] = nullptr;
	}

	delete[] grid;
	grid = nullptr;
}

Fractal::Fractal() : grid(nullptr), cols(0), rows(0), type('\0'), maxIter(512) {
	cout << "> Default constructor called...\n";
}

Fractal::Fractal(const Fractal& f) : grid(nullptr), cols(f.cols), rows(f.rows), type(f.type), maxIter(f.maxIter) {
	cout << "> Copy constructor called...\n";

	grid = new Pixel * [rows];
	for (unsigned int i = 0; i < rows; i++) {
		grid[i] = new Pixel[cols];
	}
	for (unsigned int i = 0; i < rows; i++) {
		for (unsigned int j = 0; j < cols; j++) {
			grid[i][j] = f.grid[i][j];
		}
	}
	
	if (type == 'm')
		makeMandelbrotFractal();
	else if (type == 'j')
		makeJuliaFractal();
	else {
		cout << "> ERROR: invalid type...\n";
		exit(1);
	}
	
}

Fractal::Fractal(Fractal&& f) :grid(f.grid), rows(f.rows), cols(f.cols), type(f.type), maxIter(f.maxIter) {
	cout << "> Move constructor called...\n";

	f.grid = nullptr;
	f.rows = f.cols = f.maxIter = 0;
	f.type = '/0';
}

Fractal::Fractal(unsigned int r, unsigned int c, char t) :rows(r), cols(c), grid(nullptr), type(t), maxIter(512) {
	cout << "> 3-arg constructor called...\n";

	grid = new Pixel * [rows];
	for (unsigned int i = 0; i < rows; i++) {
		grid[i] = new Pixel[cols];
	}

	if (type == 'm')
		makeMandelbrotFractal();
	else if (type == 'j')
		makeJuliaFractal();
	else {
		cout << "> ERROR: invalid type...\n";
		exit(1);
	}
}

const Fractal& Fractal::operator=(const Fractal& f) {
	cout << "> Assignment operator called...\n";

	if (this != &f) {
		rows = f.rows;
		cols = f.cols;
		grid = f.grid;
		maxIter = f.maxIter;
		type = f.type;

		if (grid != nullptr) {
			for (unsigned int i = 0; i < rows; i++) {
				delete[] grid[i];
				grid[i] = nullptr;
			}

			delete[] grid;
			grid = nullptr;
		}

		grid = new Pixel * [rows];
		for (unsigned int i = 0; i < rows; i++) {
			grid[i] = new Pixel[cols];
		}

		for (unsigned int i = 0; i < rows; i++) {
			for (unsigned int j = 0; j < cols; j++) {
				grid[i][j] = f.grid[i][j];
			}
		}
	}
	return *this;
}

Fractal& Fractal::operator=(Fractal&& f) {
	cout << "> Move assignment operator called...\n";

	if (this != &f) {
		swap(rows, f.rows);
		swap(cols, f.cols);
		swap(grid, f.grid);
		swap(maxIter, f.maxIter);
		swap(type, f.type);
	}

	return *this;
}
