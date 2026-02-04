/*
 * File: Subsequences.cpp
 * ----------------------
 * Name: [TODO: enter name here]
 * Section: [TODO: enter section leader here]
 * This file is the starter project for the Subsequences problem
 * on Assignment #3.
 * [TODO: extend the documentation]
 */

#include <iostream>
#include <string>
#include "console.h"
#include "simpio.h"
using namespace std;

/* Given two strings, returns whether the second string is a
 * subsequence of the first string.
 */
bool isSubsequence(string text, string subsequence);

// this method gets words from user and checks if one is subsequence of second
void starting();

int main() {
   
    starting();
   

    return 0;
}

void starting() {

 string text = getLine("Enter text : ");
    string subsequence =  getLine("Enter subsequence : ");
    
    if (subsequence.size()> text.size() || !isSubsequence(text, subsequence)) {
         cout << subsequence << " is not subsequence of " << text << endl;
    }
    else {
        cout << subsequence << " is subsequence of " << text << endl;

    }


}

bool isSubsequence(string text, string subsequence) {
    if (subsequence == "")return true;

    if (text == "" && subsequence != "") return false;

    if (text[0] == subsequence[0]) return isSubsequence(text.substr(1), subsequence.substr(1));
    return isSubsequence(text.substr(1), subsequence);
}