#include <iostream>
#include "ComplexMatrix.h"
using namespace std;

int main()
{
	// ========== INVERSE TESTS ==========

	//Answer=[ -2 1;1.5 -0.5]
	{
		Matrix m;
		m.setMatrix("[1 2;3 4]");
		Matrix inv = m.inverse();
		cout << "Inv 1 : "; inv.display(inv); cout << endl;
	}

	//Answer=[0 1;0.5 0]
	{
		Matrix m;
		m.setMatrix("[0 2;1 0]");
		Matrix inv = m.inverse();
		cout << "Inv 2 : "; inv.display(inv); cout << endl;
	}

	//Answer=[0.5-0.5i 0;0 -0.5i]
	{
		Matrix m;
		m.setMatrix("[1+i 0;0 2i]");
		Matrix inv = m.inverse();
		cout << "Inv 3 : "; inv.display(inv); cout << endl;
	}

	//Answer=Error---->(مصفوفه ملهاش معكوس)
	{
		Matrix m;
		m.setMatrix("[1 2;2 4]");
		Matrix inv = m.inverse();
		cout << "Inv 4 : "; inv.display(inv); cout << endl;
	}

	//Answer=Error---->(مصفوفه مش مربعه)
	{
		Matrix m;
		m.setMatrix("[1 2 3;4 5 6]");
		Matrix inv = m.inverse();
		cout << "Inv 5 : "; inv.display(inv); cout << endl;
	}

	// ========== DIVISION TESTS ==========

	//Answer=[2 -1;1 0]
	{
		Matrix m1, m2;
		m1.setMatrix("[1 2;3 4]");
		m2.setMatrix("[3 4;5 6]");
		Matrix res = m1 / m2;
		cout << "Div 1 : "; res.display(res); cout << endl;
	}

	//Answer=[1 0;0 1]
	{
		Matrix m1, m2;
		m1.setMatrix("[1+i 2;3 4-i]");
		m2.setMatrix("[1+i 2;3 4-i]");
		Matrix res = m1 / m2;
		cout << "Div 2 : "; res.display(res); cout << endl;
	}

	//Answer=[2 1]
	{
		Matrix m1, m2;
		m1.setMatrix("[1 2]");
		m2.setMatrix("[0 1;1 0]");
		Matrix res = m1 / m2;
		cout << "Div 3 : "; res.display(res); cout << endl;
	}

	//Answer=Error---->(قسمه ع مصفوفه فيها صف اصفار)
	{
		Matrix m1, m2;
		m1.setMatrix("[1 2;3 4]");
		m2.setMatrix("[0 0;1 2]");
		Matrix res = m1 / m2;
		cout << "Div 4 : "; res.display(res); cout << endl;
	}

	//Answer=Error--->(ابعاد مش زي بعض)
	{
		Matrix m1, m2;
		m1.setMatrix("[1 2 3;4 5 6]");
		m2.setMatrix("[1 2;3 4]");
		Matrix res = m1 / m2;
		cout << "Div 5 : "; res.display(res); cout << endl;
	}

	return 0;
}

