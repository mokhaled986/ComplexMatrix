#pragma once

#include <string>

class Complex
{
private:
	float real, img;

public:
	Complex(float r = 0, float i = 0);
	Complex(std::string s);
	Complex operator+(const Complex& c);
	Complex operator-(const Complex& c);
	Complex operator*(const Complex& c);
	void display();
};

class Matrix
{
private:
	Complex M[100][100];
	int rows = 0, columns = 0;
	bool error = false;

public:
	bool isError(std::string s);
	void setMatrix(std::string s);
	void display(Matrix m);
};
