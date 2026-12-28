// test_add_sub_trans.cpp
// Written by Ahmed Farg Mohamed Abo Elmaged (ID: 2500101)
// Tests Matrix operator+, operator-, and transpose()

#include <iostream>
#include "ComplexMatrix.h"
using namespace std;

int main() {
    Matrix m1, m2, result;

    // Test 1: Matrix Addition (Real numbers - Example 1 from project PDF)
    m1.setMatrix("[1 -2.5 3;4 5.25 6;7 8 9.12]");
    m2.setMatrix("[3 4.2 10.2;12 -1 0;67 2 13]");
    result = m1 + m2;
    result.display(result);
    cout << endl; // Expected: [4 1.7 13.2;16 4.25 6;74 10 22.12]

    // Test 2: Matrix Addition (Complex numbers)
    Matrix c1, c2;
    c1.setMatrix("[1+2i 3-i;4i 5]");
    c2.setMatrix("[2-i 1+i;2+i -2]");
    result = c1 + c2;
    result.display(result);
    cout << endl; // Expected: [3+i 4;2+5i 3]

    // Test 3: Matrix Addition (ERROR - mismatched dimensions)
    Matrix e1, e2;
    e1.setMatrix("[1 2;3 4]");
    e2.setMatrix("[1 2 3;4 5 6]");
    result = e1 + e2;
    result.display(result);
    cout << endl; // Expected: ERROR

    // Test 4: Matrix Subtraction (Real numbers)
    Matrix s1, s2;
    s1.setMatrix("[5 10;3 4]");
    s2.setMatrix("[2 4;1 6]");
    result = s1 - s2;
    result.display(result);
    cout << endl; // Expected: [3 6;2 -2]

    // Test 5: Matrix Subtraction (Complex numbers)
    result = c1 - c2;
    result.display(result);
    cout << endl; // Expected: [-1+3i 2-2i;-2+3i 7]

    // Test 6: Matrix Subtraction (ERROR - mismatched dimensions)
    result = e1 - e2;
    result.display(result);
    cout << endl; // Expected: ERROR

    // Test 7: Matrix Transpose (Real numbers - Example 3 from project PDF)
    Matrix t1;
    t1.setMatrix("[1 -2.5;4 5.2]");
    result = t1.transpose();
    result.display(result);
    cout << endl; // Expected: [1 4;-2.5 5.2]

    // Test 8: Matrix Transpose (Rectangular Complex matrix 2x3 -> 3x2)
    Matrix t2;
    t2.setMatrix("[1+i 2 3i;4 -5i 6]");
    result = t2.transpose();
    result.display(result);
    cout << endl; // Expected: [1+i 4;2 -5i;3i 6]

    // Test 9: Matrix Transpose (ERROR - invalid matrix input)
    Matrix tErr;
    tErr.setMatrix("[1 2 3;4 5]");
    result = tErr.transpose();
    result.display(result);
    cout << endl; // Expected: ERROR

    return 0;
}
