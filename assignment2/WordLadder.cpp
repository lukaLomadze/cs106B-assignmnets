/*
 * File: WordLadder.cpp
 * --------------------------
 * Name: [TODO: enter name here]
 * Section: [TODO: enter section leader here]
 * This file is the starter project for the Word Ladder problem.
 * [TODO: rewrite the documentation]
 */

#include <iostream>
#include "console.h"
#include "simpio.h"
#include "lexicon.h"
#include "queue.h"
#include "vector.h"
using namespace std;

void start();
void getResult(Lexicon &DataBase,string  &start,string &end);
void printResult(Vector<string>  &ladder);
Vector<string>  findLadder(Lexicon& DataBase, string  &start, string &end);
Set<string> getSimilarWords(Lexicon & DataBase, string &last);
Set<string> getOneLetterDifferent(Lexicon& DataBase,string  last,int i);


int main() {
    start();
 
    return 0;
}


// this method get first and last words from user and starts a program.
void start() {
   Lexicon DataBase("EnglishWords.dat");
    string start = "";
    string end = "";
    while (true) {
        start = getLine(" Enter start word (RETURN to quit) : ");
            if (start == "RETURN")break;
            end = getLine(" Enter destination word : ");
           getResult(DataBase, start, end);
    }
}

// this method get and  print the result according to useers information
void  getResult(Lexicon& DataBase, string  &start, string &end) {
    if (start.length() != end.length() || !DataBase.contains(start) || !DataBase.contains(end)) {
        cout << " No ladder found." << endl;
        return;
    }
    Vector<string> ladder = findLadder(DataBase, start, end);
    printResult(ladder);
 
}
// this bfs method returns ladder from start to end
Vector<string> findLadder(Lexicon &DataBase, string& start, string& end) {
    Queue<Vector<string> > ladders;
    set checkedWords;
    Vector<string> starter;

    starter += start;
    checkedWords.add(start);
    ladders.enqueue(starter);

    while (!ladders.isEmpty()) {
        Vector<string> temp = ladders.dequeue();
       
        if (temp[temp.size() - 1] == end) return temp;
        Set<string> similars = getSimilarWords(DataBase, temp[temp.size() - 1]);
        foreach (string word in similars){
            if (!checkedWords.contains(word)) {
                checkedWords.add(word);
                Vector<string> copy = temp;
                copy += word;
                ladders.enqueue(copy);
            }
        }
    }
    starter.remove(starter.size()-1);
    return starter;
}

// this method returns a set which contains words that are different from last word by 1 letter, and also DataBase contains these words
Set<string> getSimilarWords(Lexicon& DataBase, string &last) {
    Set<string> similars;
    
    for (int i = 0; i < last.length(); i++) {
        similars += getOneLetterDifferent(DataBase, last, i);
    }

    return similars;
}

// this method tries all combinations for similar words
Set<string> getOneLetterDifferent(Lexicon& DataBase, string last, int i) {
    Set<string> words;
    for (char k = 'a'; k < 'z'; k++) {
        last[i] = k;
        if (DataBase.contains(last)) {
        words += last;
        }
    }
    return words;
}



// this method just prints ladder if there is
void printResult(Vector<string>  &ladder) {
    if (ladder.isEmpty()) {
        cout << " No ladder found." << endl;
        return;
    }
    cout << " Found ladder : ";
    foreach (string word in ladder) {
        cout << word << "  ";
    }
    cout << endl;
}
