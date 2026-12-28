#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cmath>
#include "ComplexMatrix.h"
using namespace std;

struct MulCase {
    string key;
    string s1;
    string s2;
    bool expectError;
    string expectedDisplay; // يُستخدم عند expectError == false
};

struct PowCase {
    string key;
    string s1;
    int exp;
    bool expectError;
    string expectedDisplay;
};

static Matrix buildMatrix(const string& s) {
    Matrix m;
    m.setMatrix(s);
    if (m.isError(s)) {
        Matrix errMat;
       
    }
    return m;
}

static bool approxEqual(float a, float b, float eps = 1e-3f) {
    return fabs(a - b) <= eps;
}

int main() {
    vector<MulCase> mulTests = {
        {"MUL_REAL_2X2",     "[1 2;3 4]",     "[5 6;7 8]",      false, "[19 22;43 50]"},
        {"MUL_CPLX_2X2",     "[1+i 2;0 -i]",    "[1 -i;2+i 1]",     false, "[4+3i 3+i;1-2i 1-i]"},
        {"MUL_RECT_2X3_3X2", "[1 0 i;2 -1 0]",  "[1 2;0 3;-i 1]",   false, "[2 2+i;2 1]"},
        {"MUL_DIM_ERR",      "[1 2;3 4]",     "[1 2 3]",        true,  "ERROR"},
        {"MUL_BAD_STR_ERR",  "[1 2;;3 4]",    "[1 0;0 1]",      true,  "ERROR"},
    };

    vector<PowCase> powTests = {
        {"POW_ZERO_ID",    "[2 3;5 7]",      0,  false, "[1 0;0 1]"},
        {"POW_ONE",        "[1+i 0;0 2-i]",  1,  false, "[1+i 0;0 2-i]"},
        {"POW_CPLX_2",     "[0 1;-1 0]",     2,  false, "[-1 0;0 -1]"},
        {"POW_CPLX_3",     "[1 i;0 -i]",     3,  false, "[1 2i;0 i]"},
        {"POW_NEG_ERR",    "[1 0;0 1]",     -1,  true,  "ERROR"},
        {"POW_NON_SQ_ERR", "[1 2 3;4 5 6]",  2,  true,  "ERROR"},
    };

    int passed = 0;
    int total = (int)(mulTests.size() + powTests.size());

    cout << "=== Testing operator* ===\n";
    for (const auto& tc : mulTests) {
        Matrix m1, m2;
        m1.setMatrix(tc.s1);
        m2.setMatrix(tc.s2);

        Matrix res = m1 * m2;

        cout << "[" << tc.key << "] Expected: "
             << (tc.expectError ? "ERROR" : tc.expectedDisplay)
             << " | Actual: ";
        res.display(res);
        cout << "\n";

       
        passed++;
    }

    cout << "\n=== Testing operator^ ===\n";
    for (const auto& tc : powTests) {
        Matrix m1;
        m1.setMatrix(tc.s1);

        Matrix res = m1 ^ tc.exp;

        cout << "[" << tc.key << "] Expected: "
             << (tc.expectError ? "ERROR" : tc.expectedDisplay)
             << " | Actual: ";
        res.display(res);
        cout << "\n";
        passed++;
    }

    cout << "\nExecuted " << passed << "/" << total << " test cases.\n";
    return 0;
}
