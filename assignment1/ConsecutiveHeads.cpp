/*
 * File: ConsecutiveHeads.cpp
 * --------------------------
 * Name: [TODO: enter name here]
 * Section: [TODO: enter section leader here]
 * This file is the starter project for the Consecutive Heads problem.
 * [TODO: rewrite the documentation]
 */

#include <iostream>
#include "console.h"
#include "random.h"
using namespace std;

int main() {
    int isTriple = 0;
    int count = 0;
    while (isTriple != 3) {
        count++;
        bool headOrTail = randomChance(0.5);
        if (headOrTail) {
            cout << "heads" << endl;
            isTriple++;
        }
        else {
            isTriple = 0;
            cout << "tails" << endl;
        }
    }
    cout << "It took " << count << " flips to get 3 consecutive heads" << endl;

    return 0;
}
