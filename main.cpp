#include <iostream>
#include "ComplexMatrix.h"
using namespace std;

int main()
{
    string s;Matrix m1;
	getline(cin, s);
	m1.setMatrix(s);
	m1.isError(s);
	if (m1.isError(s)) { cout << "ERROR"; return 0; }
   char oprator;
   cin >> oprator;
   m1.getOperator(oprator,m1);
    return 0;
}