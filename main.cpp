#include <iostream>
#include "ComplexMatrix.h"
using namespace std;

int main()
{
    string s;Matrix m1;
	getline(cin, s);
   m1.setMatrix(s);
   char oprator;
   cin >> oprator;
   cin.ignore(1000, '\n');
   switch (oprator) {
   case '+': {
	   string s2;Matrix m2;
	  getline(cin, s2);
	   m2.setMatrix(s2);
	   Matrix result = m1 + m2;
	   result.display(result);
	   break;
   }
   case'-': {
	   string s2;Matrix m2;
	   getline(cin, s2);
	   m2.setMatrix(s2);
	   Matrix result = m1 - m2;
	   result.display(result);
	   break;
   
   }
   case'*': {
	   string s2;Matrix m2;
	   getline(cin, s2);
	   m2.setMatrix(s2);
	   Matrix result = m1 * m2;
	   result.display(result);
	   break;
   }
   case'/': {
	   string s2;Matrix m2;
	   getline(cin, s2);
	   m2.setMatrix(s2);
	   Matrix result = m1 / m2;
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
	   if (error)cout << "Error";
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
    return 0;
}