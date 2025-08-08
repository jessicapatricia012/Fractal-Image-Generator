#ifndef FRACTAL_HPP
#define FRACTAL_HPP

#include "Pixel.hpp"
#include "Complex.hpp"

class Fractal {
	unsigned int cols;
	Pixel** grid;
	unsigned int maxIter;
	unsigned int rows;
	char type;

	unsigned int determinePixelColor(Complex, Complex);
	void makeJuliaFractal();
	void makeMandelbrotFractal();

public:
	~Fractal();
	Fractal();
	Fractal(const Fractal&);
	Fractal(Fractal&&);
	Fractal(unsigned int, unsigned int, char);
	const Fractal& operator=(const Fractal&);
	Fractal& operator=(Fractal&&);

	friend void saveToPPM(Fractal&, const char*);
};

Pixel convertToPixel(unsigned int color);

#endif
