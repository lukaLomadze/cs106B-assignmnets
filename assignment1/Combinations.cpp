/*
 * File: Combinations.cpp
 * ----------------------
 * Name: [TODO: enter name here]
 * Section: [TODO: enter section leader here]
 * This file is the starter project for the Combinations problem.
 * [TODO: rewrite the documentation]
 */

#include <iostream>
#include "console.h"
using namespace std;

int paskal(int n, int k);

int main() {
   
    
    cout << paskal(6, 2) << endl;

    return 0;
}

int paskal(int n, int k) {
    if (n == k || k == 0) return 1;

    return paskal(n - 1, k) + paskal(n - 1, k - 1);
}


