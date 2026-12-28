#include<iostream>
#include<string>
#include<cstdlib>
#include<sstream>
#include "ComplexMatrix.h"
using namespace std;

Complex::Complex(float r, float i) : real(r), img(i) {}

float Complex::getreal() const {
	return real;
}

float Complex::getimg() const {
	return img;
}
bool Complex::isError() { return error; }
Complex::Complex(string s)
{
	if (s.empty())
	{
		real = 0;
		img = 0;
		return;
	}
	if (s == "i")
	{
		real = 0;
		img = 1;
		return;
	}
	else if (s == "-i")
	{
		real = 0;
		img = -1;
		return;
	}
	else {
		int i = 1;
		while (i < (int)s.length() && s[i] != '+' && s[i] != '-')
			i++;
		int dotreal = 0;int dotimg = 0;

		if (i == (int)s.length() && s[i - 1] != 'i')
		{

			real = atof(s.c_str());
			img = 0;
		}
		else if (i == (int)s.length() && s[i - 1] == 'i') {
			real = 0;
			string im = s.substr(0, (int)s.length() - 1);
			if (im == "")
				img = 1;
			else if (im == "-")
				img = -1;
			else
				img = atof(im.c_str());
		}
		else
		{
			string r = s.substr(0, i);for (int w = 0;w < r.length();w++) {

				if (r[w] == '.')
					dotreal++;
			}
			string im = s.substr(i, (int)s.length() - i - 1);
			for (int w = 0;w < im.length();w++) {
				if (im[w] == '.')
					dotimg++;
			}
			if (dotreal > 1 || dotimg > 1)
			{
				error = true;
				return;
			}
			real = atof(r.c_str());
			if (im == "+")
				img = 1;
			else if (im == "-")
				img = -1;
			else
				img = atof(im.c_str());
		}
	}
}

Complex Complex::operator+(const Complex& c) const
{
	return Complex(real + c.real, img + c.img);
}

Complex Complex::operator-(const Complex& c) const
{
	return Complex(real - c.real, img - c.img);
}

Complex Complex::operator*(const Complex& c) const
{
	return Complex(real * c.real - img * c.img, real * c.img + img * c.real);
}

void Complex::display()const
{
	float r = real;
	float im = img;

	if (r > -1e-5 && r < 1e-5) r = 0;
	if (im > -1e-5 && im < 1e-5) im = 0;

	if (r == 0 && im == 0)
		cout << 0;
	else if (r == 0)
		cout << im << "i";
	else if (im > 0)
		cout << r << "+" << im << "i";
	else if (im < 0)
		cout << r << im << "i";
	else
		cout << r;
}

bool Matrix::isError(string s)
{
	if (error)
	{
	
		return true;
	}	
	if (s.length() < 3 || s[0] != '[' || s[s.length() - 1] != ']')
	{
		error = true;
		return true;
	}

	for (int i = 0; i + 1 < (int)s.length(); i++) {
		if ((s[i] == '+' && s[i + 1] == '+') || (s[i] == '-' && s[i + 1] == '-') ||
			(s[i] == ';' && s[i + 1] == ';') || (s[i] == '.' && s[i + 1] == '.') ||
			(s[i] == 'i' && s[i + 1] == 'i') || (s[i] == '+' && s[i + 1] == '-') ||
			(s[i] == '-' && s[i + 1] == '+'))
		{
			error = true;
			return true;
		}
		if (s[i] == ';' && (i == 1 || i == (int)s.length() - 2))
		{
			error = true;
			return true;
		}
	}
	return false;
}

void Matrix::setMatrix(string s)
{
	isError(s);
	if (error) {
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
			for (int i = 0; i < (int)element.length(); i++) {
				if (element[i] != '0' && element[i] != '+' && element[i] != '-' && element[i] != 'i' && element[i] != '1'
					&& element[i] != '2' && element[i] != '3' && element[i] != '4' && element[i] != '5'
					&& element[i] != '6' && element[i] != '7' && element[i] != '8' && element[i] != '9' && element[i] != '.')
				{
					error = true;
					return;
				}
				for (int j = 0; j < (int)element.length(); j++) {
					if (element[j] == 'i' && j != (int)element.length() - 1) {
						error = true;
						return;
					}
				}
			}
			Complex o(element);
			if (o.isError())
			{
				error = true;
				return;
			};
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

void Matrix::display(const Matrix& m)
{
	if (m.error) {
		cout << "ERROR";
		return;
	}
	cout << "[";
	for (int n = 0; n < m.rows; n++) {
		for (int c = 0; c < m.columns; c++) {
			m.M[n][c].display();
			if (c < m.columns - 1)
				cout << " ";
		}
		if (n < m.rows - 1)
			cout << ";";
	}
	cout << "]";
}

Matrix Matrix::operator*(const Matrix& m) const
{
	Matrix F;
	F.error = true;
	if (error || m.error || columns != m.rows)
	{
		return F;
	}
	Matrix w;
	w.rows = rows;
	w.columns = m.columns;
	w.error = false;
	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < m.columns; j++)
		{
			w.M[i][j] = Complex(0, 0);
			for (int k = 0; k < columns; k++)
			{
				w.M[i][j] = w.M[i][j] + M[i][k] * m.M[k][j];
			}
		}
	}
	return w;
}

Matrix Matrix::operator^(int n)
{
	Matrix F;
	F.error = true;
	if (error || rows != columns || n < 0)
	{
		return F;
	}

	Matrix result;
	result.rows = rows;
	result.columns = columns;
	result.error = false;

	Matrix base;
	base.rows = rows;
	base.columns = columns;
	base.error = false;

	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < columns; j++)
		{
			base.M[i][j] = M[i][j];
			result.M[i][j] = (i == j) ? Complex(1, 0) : Complex(0, 0);
		}
	}

	if (n == 0)
	{
		return result;
	}

	int exp = n;
	while (exp > 0)
	{
		if (exp % 2 == 1)
		{
			result = result * base;
			if (result.error)
				return F;
		}
		exp /= 2;
		if (exp > 0)
		{
			base = base * base;
			if (base.error)
				return F;
		}
	}

	return result;
}

Matrix Matrix::inverse() const
{
	Matrix F;
	F.error = true;

	if (rows != columns || error == true || rows == 0)
	{
		return F;
	}

	Matrix main;
	main.rows = rows;
	main.columns = columns;
	main.error = false;

	Matrix result;
	result.rows = rows;
	result.columns = columns;
	result.error = false;

	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < columns; j++)
		{
			main.M[i][j] = M[i][j];

			if (i == j)
				result.M[i][j] = Complex(1, 0);
			else
				result.M[i][j] = Complex(0, 0);
		}
	}

	for (int col = 0; col < columns; col++)
	{
		int maxRow = col;
		double largest = 0.0;

		for (int row = col; row < rows; row++)
		{
			double r = main.M[row][col].getreal();
			double im = main.M[row][col].getimg();
			double magn = r * r + im * im;

			if (magn > largest)
			{
				largest = magn;
				maxRow = row;
			}
		}

		if (largest < 1e-12)
		{
			return F;
		}

		if (maxRow != col)
		{
			for (int j = 0; j < columns; j++)
			{
				Complex temp1 = main.M[col][j];
				main.M[col][j] = main.M[maxRow][j];
				main.M[maxRow][j] = temp1;

				Complex temp2 = result.M[col][j];
				result.M[col][j] = result.M[maxRow][j];
				result.M[maxRow][j] = temp2;
			}
		}

		Complex max = main.M[col][col];
		double denom = max.getreal() * max.getreal() + max.getimg() * max.getimg();
		Complex invPivot(max.getreal() / denom, -max.getimg() / denom);

		for (int j = 0; j < columns; j++)
		{
			main.M[col][j] = main.M[col][j] * invPivot;
			result.M[col][j] = result.M[col][j] * invPivot;
		}

		for (int row = 0; row < rows; row++)
		{
			if (row == col)
				continue;

			Complex factor = Complex(-1, 0) * main.M[row][col];
			for (int j = 0; j < columns; j++)
			{
				main.M[row][j] = main.M[row][j] + (factor * main.M[col][j]);
				result.M[row][j] = result.M[row][j] + (factor * result.M[col][j]);
			}
		}
	}
	return result;
}

Matrix Matrix::operator/(const Matrix& m) const
{
	Matrix F;
	F.error = true;
	if (error || m.error || m.columns != m.rows || columns != m.rows)
	{
		return F;
	}
	Matrix inv = m.inverse();
	if (inv.error)
	{
		return F;
	}
	return operator*(inv);
}

Matrix Matrix::operator+(const Matrix& m) const
{
	Matrix F;
	F.error = true;
	if (error || m.error || rows != m.rows || columns != m.columns)
	{
		return F;
	}
	Matrix w;
	w.rows = rows;
	w.columns = columns;
	w.error = false;
	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < columns; j++)
		{
			w.M[i][j] = M[i][j] + m.M[i][j];
		}
	}
	return w;
}

Matrix Matrix::operator-(const Matrix& m) const
{
	Matrix F;
	F.error = true;
	if (error || m.error || rows != m.rows || columns != m.columns)
	{
		return F;
	}
	Matrix w;
	w.rows = rows;
	w.columns = columns;
	w.error = false;
	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < columns; j++)
		{
			w.M[i][j] = M[i][j] - m.M[i][j];
		}
	}
	return w;
}

Matrix Matrix::transpose()
{
	Matrix F;
	F.error = true;
	if (error)
	{
		return F;
	}
	Matrix result;
	result.rows = columns;
	result.columns = rows;
	result.error = false;
	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < columns; j++)
		{
			result.M[j][i] = M[i][j];
		}
	}
	return result;
}
Complex Matrix::determinant(bool& determinantError) const
{
	if (error || columns != rows)
	{
		determinantError = true;
		return Complex(0, 0);
	}
	determinantError = false;

	Complex A[100][100];
	for (int i = 0; i < rows; i++)
		for (int j = 0; j < columns; j++)
			A[i][j] = M[i][j];

	int sign = 1;

	for (int i = 0; i < columns; i++)
	{
		Complex p = A[i][i];
		double a = p.getreal();
		double b = p.getimg();
		double denom = a * a + b * b;

		if (denom < 1e-12)
		{
			int swapRow = -1;
			for (int r = i + 1; r < rows; r++)
			{
				double ra = A[r][i].getreal();
				double rb = A[r][i].getimg();
				if (ra * ra + rb * rb >= 1e-12)
				{
					swapRow = r;
					break;
				}
			}

			if (swapRow == -1)
				return Complex(0, 0);

			for (int k = 0; k < columns; k++)
			{
				Complex temp = A[i][k];
				A[i][k] = A[swapRow][k];
				A[swapRow][k] = temp;
			}

			sign = -sign;

			p = A[i][i];
			a = p.getreal();
			b = p.getimg();
			denom = a * a + b * b;
		}

		Complex invPivot(a / denom, -b / denom);

		for (int j = i + 1; j < rows; j++)
		{
			Complex factor = A[j][i] * invPivot;
			for (int k = 0; k < columns; k++)
				A[j][k] = A[j][k] - factor * A[i][k];
		}
	}
	Complex c(sign, 0);
	for (int i = 0; i < rows; i++)
		c = c * A[i][i];

	return c;
}
void Matrix::getOperator(char o, Matrix m1) const
{
	cin.ignore(1000, '\n');
	switch (o) {
	case '+': {
		string s2;Matrix m2;
		getline(cin, s2);
		m2.setMatrix(s2);
		m2.isError(s2);
		if (m2.isError(s2)) { cout << "ERROR"; return; }
		Matrix result = m1 + m2;
		result.display(result);
		break;
	}
	case'-': {
		string s2;Matrix m2;
		getline(cin, s2);
		m2.setMatrix(s2);
		m2.isError(s2);
		if (m2.isError(s2)) { cout << "ERROR"; return; }
		Matrix result = m1 - m2;
		result.display(result);
		break;

	}
	case'*': {
		string s2;Matrix m2;
		getline(cin, s2);
		m2.setMatrix(s2);
		m2.isError(s2);
		if (m2.isError(s2)) { cout << "ERROR"; return; }
		Matrix result = m1 * m2;
		result.display(result);
		break;
	}
	case'/': {
		string s2;Matrix m2;
		getline(cin, s2);
		m2.setMatrix(s2);
		m2.isError(s2);
		if (m2.isError(s2)) { cout << "ERROR"; return; }
		Matrix result = m1 / m2;
		if (result.isError(s2)){
			cout<<"ERROR";return;};
		result.display(result);
		break;
	}case'^': {
		int n;
		cin >> n;
		Matrix result = m1 ^ n;
		result.display(result);
		break;
	}
	case'D':
	case'd': {
		bool error = false;
		Complex result = m1.determinant(error);
		if (error)cout << "ERROR";
		else result.display();
		break;
	}
	case'T':
	case't': {
		Matrix result = m1.transpose();
		result.display(result);
		break;
	}
	case 'i':
	case'I': {
		Matrix result = m1.inverse();
		result.display(result);
		break;
	}
	default:cout << "ERROR";

	}
}
