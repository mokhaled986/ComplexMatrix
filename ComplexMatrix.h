#pragma once

#include <string>

class Complex
{
private:
	float real, img;
	bool error = false;

public:
	Complex(float r = 0, float i = 0);
	bool isError();
	Complex(std::string s);
	float getreal() const;
	float getimg() const;
	Complex operator+(const Complex& c) const;
	Complex operator-(const Complex& c) const;
	Complex operator*(const Complex& c) const;
	void display() const;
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
	void display(const Matrix& m);
	Matrix operator*(const Matrix& m) const;
	Matrix operator^(int n);
	Matrix operator+(const Matrix& m) const;
	Matrix operator-(const Matrix& m) const;
	Matrix operator/(const Matrix& m) const;
	Matrix inverse() const;
	Matrix transpose();
	Complex determinant(bool& determinantError) const;
	void getOperator(char,Matrix) const;
};