/*
 * File: RandomWriter.cpp
 * ----------------------
 * Name: [TODO: enter name here]
 * Section: [TODO: enter section leader here]
 * This file is the starter project for the Random Writer problem.
 * [TODO: rewrite the documentation]
 */

#include <iostream>
#include <fstream>
#include "console.h"
#include "simpio.h"
#include "random.h"
#include <map.h>

using namespace std;

const int NUM_LETTER = 2000;

void readInfo();
void readFile(ifstream& File, int n);
void generateText(Map<string, Vector<char>>& parts);
void writeText(Map<string, Vector<char>>& parts, string& starter);
char writeLetter(Map<string, Vector<char>>& parts, string& starter);


int main() {
    readInfo();
    cout << endl;
    return 0;
}

// this method reads filename and Markov model number from user and calls another method to read file
void readInfo() {
string fileName = "";
    ifstream File;
    while (true) {
        fileName = getLine("enter filename : ");
        File.open(fileName);
        if (!File.fail()) {
            break;
        }
        else {
            cout << "enter valid filename!" << endl;
        }
    }
    int n = 0;
    while (true) {
        n = getInteger("enter number from 1 to 10 : ");
        if (n <= 10 && n >= 1) break;
        cout << "enter valid number! " << endl;
    }

    readFile(File, n);



}

// this method reads file and calls another method to generate text
void readFile(ifstream &File, int n) {
    char ch;
    
    string temp = "";
    Map<string, Vector<char> > parts;

    for (int i = 0; i < n; i++) {
        File.get(ch);
        if (File.fail())break;
        temp += ch;
    }
    while (true) {
        File.get(ch);
        if (File.fail())break;
       
        parts[temp] += ch;
        temp = temp.substr(1, temp.size() - 1) + ch;
    
    }

    generateText(parts);

}


// this method generates text, finds and starts writing text from string that is the most common
void generateText(Map<string, Vector<char>>& parts) {
    string maxSequence = "";
    int n = 0;
    for (string a : parts) {
        int size = parts[a].size();
        if (n < size) {
            maxSequence = a;
            n = size;
        }
   
}  writeText(parts, maxSequence);


}

//this method writes generated text
void writeText(Map<string, Vector<char>>& parts, string &starter) {
   
    string temp = starter;
   // cout << temp;
    for (int i = 0; i < NUM_LETTER - starter.size(); i++) {
       temp+= writeLetter(parts, starter);
    
    }

    cout << temp <<  endl;

}

// this method returs one  random letter according to previous choices
char writeLetter(Map<string, Vector<char>>& parts, string &starter) {
    
    int k = randomInteger(0, parts[starter].size()-1);
    char newChar = parts[starter][k];
   // cout << newChar;
 
    starter = starter.substr(1, starter.size()) + newChar;
    return newChar;


}