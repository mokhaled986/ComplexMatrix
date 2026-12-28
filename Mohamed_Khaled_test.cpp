#include <iostream>
#include <string>
#include "ComplexMatrix.h"

using namespace std;

int main() {
    // Test 1: Valid Matrix Input
    // Input:    [1 2;3 4]
    // Expected: [1 2;3 4]
    string validInput = "[1 2;3 4]";
    Matrix m1;
    m1.setMatrix(validInput);
    if (m1.isError(validInput)) {
        cout << "ERROR";
    }
    else {
        m1.display(m1);
    }
    cout << endl;

    // Test 2: Invalid Syntax (Missing Bracket)
    // Input:    [1 2;3 4
    // Expected: ERROR
    string badSyntax = "[1 2;3 4";
    Matrix m2;
    m2.setMatrix(badSyntax);
    if (m2.isError(badSyntax)) {
        cout << "ERROR";
    }
    else {
        m2.display(m2);
    }
    cout << endl;

    // Test 3: Inconsistent Row Sizes
    // Input:    [1 2;3 4 5]
    // Expected: ERROR
    string badRows = "[1 2;3 4 5]";
    Matrix m3;
    m3.setMatrix(badRows);
    if (m3.isError(badRows)) {
        cout << "ERROR";
    }
    else {
        m3.display(m3);
    }
    cout << endl;

    // Test 4: Division by Singular Matrix (det = 0)
    // Input:    [1 2;3 4] / [1 2;2 4]
    // Expected: ERROR
    Matrix a, b;
    a.setMatrix("[1 2;3 4]");
    b.setMatrix("[1 2;2 4]");
    Matrix result = a / b;
    result.display(result);
    cout << endl;

    return 0;
}