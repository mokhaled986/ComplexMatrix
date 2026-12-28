#include <iostream>
#include <string>
#include "ComplexMatrix.h"

using namespace std;

void testDet(string testName, string matrixStr, string expected) {
    Matrix m;
    m.setMatrix(matrixStr);
    bool detError = false;
    Complex result = m.determinant(detError);

    cout << testName << " -> ";
    if (detError) {
        cout << "ERROR";
    } else {
        result.display();
    }
    cout << "   (Expected: " << expected << ")" << endl;
}

int main() {
    cout << "=== Testing Matrix::determinant ===" << endl;

    // 1. 1x1 Matrix
    testDet("1x1 Matrix", "[5+2i]", "5+2i");

    // 2. 2x2 Real
    testDet("2x2 Real", "[1 2;3 4]", "-2");

    // 3. 2x2 Complex
    testDet("2x2 Complex", "[1+i 2;3-i 4i]", "-10+6i");

    // 4. 2x2 Row Swap (Zero Pivot)
    testDet("2x2 Row Swap (Zero Pivot)", "[0 2;3 4]", "-6");

    // 5. 3x3 Real
    testDet("3x3 Real", "[1 2 3;0 4 5;1 0 6]", "22");

    // 6. 3x3 Singular (Det = 0)
    testDet("3x3 Singular (Det = 0)", "[1 2 3;4 5 6;7 8 9]", "0");

    // 7. Non-Square (2x3)
    testDet("Non-Square (2x3)", "[1 2 3;4 5 6]", "ERROR");

    // 8. Invalid Input Matrix
    testDet("Invalid Input Matrix", "[1 2;3]", "ERROR");

    // 9. Optional manual test via getOperator
    /*
    string s;
    char op;
    cout << "\nEnter matrix: ";
    getline(cin, s);
    cout << "Enter operator (D): ";
    cin >> op;
    Matrix userM;
    userM.setMatrix(s);
    userM.getOperator(op, userM);
    cout << endl;
    */

    return 0;
}
