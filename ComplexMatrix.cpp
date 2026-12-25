#include<iostream>
#include<string>
#include<cstdlib>
#include<sstream>
#include "ComplexMatrix.h"
using namespace std;
Complex::Complex(float r , float i ) :real(r), img(i) {}
Complex::Complex(string s)
{
	int i = 0;
	while (s[i] != '+' && s[i] != '-' && i < s.length())
		i++;
	if (i == s.length())
	{
		real = atof(s.c_str());
		img = 0;
	}
	else
	{
		string r = s.substr(0, i);
		string im = s.substr(i, s.length() - i - 1);
		real = atof(r.c_str());
		img = atof(im.c_str());
	}

}
Complex Complex::operator+(const Complex& c)
{
	return Complex(real + c.real, img + c.img);
}

Complex Complex::operator-(const Complex& c)
{
	return Complex(real - c.real, img - c.img);
}

Complex Complex::operator*(const Complex& c)
{
	return Complex(real * c.real - img * c.img, real * c.img + img * c.real);
}

void Complex::display()
{
	if (img > 0)
		cout << real << "+" << img << "i";
	else if (img < 0)
		cout << real << img << "i";
	else
		cout << real;
}

bool Matrix::isError(string s)
{
	if (error)
		return true;
	if ((s.length() >= 0 && s.length() < 3) || s[0] != '[' || s[s.length() - 1] != ']')
	{
		error = true;
		cout << "ERROR";
		return true;
	}

	for (int i = 0; i + 1 < s.length(); i++) {
		if ((s[i] == '+' && s[i + 1] == '+') || (s[i] == '-' && s[i + 1] == '-') ||
			(s[i] == ';' && s[i + 1] == ';') || (s[i] == '.' && s[i + 1] == '.') ||
			(s[i] == 'i' && s[i + 1] == 'i') || (s[i] == '+' && s[i + 1] == '-') ||
			(s[i] == '-' && s[i + 1] == '+'))
		{
			error = true;
			cout << "ERROR";
			return true;
		}
		if (s[i] == ';' && (i == 1 || i == s.length() - 2))
		{
			error = true;
			cout << "ERROR";
			return true;
		}
	}
	return false;
}

void Matrix::setMatrix(string s)
{
	isError(s);
	if (error) {
		cout << "ERROR";
		return;
	}

	string values = s.substr(1, s.length() - 2);
	stringstream var1(values);
	string line;

	while (getline(var1, line, ';'))
	{
		stringstream var2(line);
		string element;
		int c = 0;
		while (var2 >> element)
		{
			for (int i = 0; i < element.length(); i++) {
				if (element[i] != '0' && element[i] != '+' && element[i] != '-' && element[i] != 'i' && element[i] != '1'
					&& element[i] != '2' && element[i] != '3' && element[i] != '4' && element[i] != '5'
					&& element[i] != '6' && element[i] != '7' && element[i] != '8' && element[i] != '9' && element[i] != '.')
				{
					error = true;
					cout << "ERROR";
					return;
				}
				for (int j = 0; j < element.length(); j++) {
					if (element[j] == 'i' && j != element.length() - 1) {
						error = true;
						cout << "ERROR";
						return;
					}
				}
			}
			M[rows][c] = Complex(element);
			c++;
		}

		if (rows == 0)
			columns = c;
		else if (c != columns) {
			error = true;
			return;
		}
		rows++;
	}
}

void Matrix::display(Matrix m)
{
	if (error)
		return;

	cout << "[";
	for (int n = 0; n < rows; n++) {
		for (int c = 0; c < columns; c++) {
			M[n][c].display();
			if (c < columns - 1)
				cout << " ";
		}
		if (n < rows - 1)
			cout << ";";
	}
	cout << "]";
}

