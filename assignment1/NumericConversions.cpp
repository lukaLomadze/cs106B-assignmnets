/*
 * File: NumericConversions.cpp
 * ---------------------------
 * Name: [TODO: enter name here]
 * Section: [TODO: enter section leader here]
 * This file is the starter project for the Numeric Conversions problem.
 * [TODO: rewrite the documentation]
 */

#include <iostream>
#include <string>
#include "console.h"
using namespace std;

/* Function prototypes */

string intToString(int n);
int stringToInt(string str);


int main() {
    cout << stringToInt("0") << endl;
    return 0;
}

string intToString(int n) {
    if (n < 0) return "-" + intToString(-n);
    if (n == 0) return "0";
    string temp = string("") + (char)(n % 10 + '0');
    if (n < 10)return temp;
   
    return intToString(n / 10) + temp;

}
int stringToInt(string str) {
    int isNegative = 1;
    if (str[0] == '-') {
        isNegative *= -1;;
        str = str.substr(1);
    }

    if (str.size() == 1) return isNegative * (str[0] - '0');

    return isNegative * (stringToInt(str.substr(0, str.size() - 1)) * 10 + (str[str.size() - 1] - '0'));
    return 0;
}

