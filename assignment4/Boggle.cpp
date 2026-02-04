/*
 * File: Boggle.cpp
 * ----------------
 * Name: [TODO: enter name here]
 * Section: [TODO: enter section leader here]
 * This file is the main starter file for Assignment #4, Boggle.
 * [TODO: extend the documentation]
 */

#include <iostream>
#include "gboggle.h"
#include "grid.h"
#include "gwindow.h"
#include "lexicon.h"
#include "random.h"
#include "simpio.h"
using namespace std;

/* Constants */

const int BOGGLE_WINDOW_WIDTH = 650;
const int BOGGLE_WINDOW_HEIGHT = 350;

const string STANDARD_CUBES[16]  = {
    "AAEEGN", "ABBJOO", "ACHOPS", "AFFKPS",
    "AOOTTW", "CIMOTU", "DEILRX", "DELRVY",
    "DISTTY", "EEGHNW", "EEINSU", "EHRTVW",
    "EIOSST", "ELRTTY", "HIMNQU", "HLNNRZ"
};
 
const string BIG_BOGGLE_CUBES[25]  = {
    "AAAFRS", "AAEEEE", "AAFIRS", "ADENNN", "AEEEEM",
    "AEEGMU", "AEGMNN", "AFIRSY", "BJKQXZ", "CCNSTW",
    "CEIILT", "CEILPT", "CEIPST", "DDLNOR", "DDHNOT",
    "DHHLOR", "DHLNOR", "EIIITT", "EMOTTT", "ENSSSU",
    "FIPRSY", "GORRVW", "HIPRRY", "NOOTUW", "OOOTTU"
};



struct point {
    int x = 0;
    int y = 0;
    point(int a = 0, int b = 0) {
        x = a;
        y = b;
    }
};

/* Function prototypes */

void welcome();
void giveInstructions();
void starting();
// This method gets what size of boggle player wants to play
int getSize();
// This method generates a board
void getboard(Grid<char>& board);
// This method gets a configuration string if a player wants it
string getConfig(int size);
// This method returns true if player want to configure his own cubes
bool wantsCubeConfig();
// This method  gets configurations of cubes bu player
void  getCubeConfig(Vector<string>& dices, int size);
// This method  fills board with forced configuration
void fillBoardWithConfig(Grid<char>& board, string& config);
// This method fills board with random chars from dices
void fillBoard(Grid<char>& board, Vector<string>& dices);
// This method includes players part
void playersTurn(Grid<char>& board, Lexicon& lex, Set<string>& guessedWords);
// This method check if it is possible to make a word on board
bool possibleToCreate(Grid<char>& board, string& word);
// This method return coordinats of first letter on board 
Vector<point > getFirstLetter(Grid<char>& board, string& word);
// This RECURSIVE method checks every possible varietis to detect if player enetered valid word
bool possibleToCreateRecursive(Grid<char>& board, string& word, Grid<bool>& visited, point first, int index);
// This method return neighbours which is one particular char
Vector<point > getNeighbours(Grid<char>& board, char ch, Grid<bool>& visited, point& first);
// This method returns every neighbour
Vector<point >getAllNeighbour(point& first, int size);
// This method highligts or unhighlights cubes which are used for a word
void paintCubes(Grid<bool>& visited, bool paint);
// This method is for computer, to find and write every word
void computersTurn(Grid<char>& board, Lexicon& lex, Set<string>& guessedWords);
// This method finds every word which is possible to make on the board
void computersPlay(Grid<char>& board, Lexicon& lex, Set<string>& guessedWords, Set<string>& generated, Grid<bool>& visited, string word, point p);

/* Main program */

int main() {
    GWindow gw(BOGGLE_WINDOW_WIDTH, BOGGLE_WINDOW_HEIGHT);
    welcome();
    giveInstructions();

    while (true) {
        initGBoggle(gw);
        starting();
        string tryAgain = getLine("Do you want to try again? (NO if you want to quit)");
        if (tryAgain == "no") {
            cout << "Good bye!" << endl;
            break;
        }
    }
    return 0;
}
void starting() {
    int size = getSize();
    drawBoard(size, size);
    Grid<char> board(size, size);
    getboard(board);
    Lexicon lex("Englishwords.dat");
    Set<string> guessedWords;

    playersTurn(board, lex, guessedWords);
    computersTurn(board, lex, guessedWords);
}
void computersTurn(Grid<char>& board, Lexicon& lex, Set<string>& guessedWords) {
    Set<string> generated;
    Grid<bool> visited(board.numCols(), board.numCols());
    for (int i = 0; i < board.numCols(); i++) {
        for (int j = 0; j < board.numCols(); j++) {
            visited[j][i] = true;
            string first = string() + board[j][i];
            computersPlay(board, lex, guessedWords, generated, visited, first, point(i, j));
            visited[j][i] = false;
        }
    }
    for (string s : generated) {
        recordWordForPlayer(s, COMPUTER);
    }
}
void computersPlay(Grid<char>& board, Lexicon& lex, Set<string>& guessedWords, Set<string>& generated, Grid<bool>& visited, string word, point p) {
    Vector<point> neigh = getAllNeighbour(p, board.numCols());
    for (int n = 0; n < neigh.size(); n++) {
        if (visited[neigh[n].y][neigh[n].x]) continue;
        visited[neigh[n].y][neigh[n].x] = true;
        word += tolower(board[neigh[n].y][neigh[n].x]);
        if (word.size() > 3 && lex.contains(word) && !guessedWords.contains(word)) {
            generated.add(word);
        }
        if (lex.containsPrefix(word)) {
            computersPlay(board, lex, guessedWords, generated, visited, word, neigh[n]);
        }
        visited[neigh[n].y][neigh[n].x] = false;
        word = word.substr(0, word.size() - 1);
    }
}
void paintCubes(Grid<bool>& visited, bool paint) {
    for (int i = 0; i < visited.numCols(); i++) {
        for (int j = 0; j < visited.numCols(); j++) {
            if (visited[j][i]) {
                highlightCube(j, i, paint);
            }
        }
    }
}
Vector<point > getAllNeighbour(point& first, int size) {
    Vector<point> neigh;
    for (int a = -1; a <= 1; a++) {
        for (int b = -1; b <= 1; b++) {
            if (!(first.x + a < 0) && !(first.x + a > size - 1) && !(first.y + b < 0) && !(first.y + b > size - 1) && !(a == 0 && b == 0)) {
                neigh += point(first.x + a, first.y + b);

            }
        }
    }
    return neigh;
}
Vector<point > getNeighbours(Grid<char>& board, char ch, Grid<bool>& visited, point& first) {
    Vector<point> neigh = getAllNeighbour(first, board.numRows());
    Vector<point> news;
    for (int i = 0; i < neigh.size(); i++) {
        point p = neigh[i];
        if (tolower(board[p.y][p.x]) == tolower(ch) && !visited[p.y][p.x]) {
            news.add(p);
        }
    }
    return news;
}
bool possibleToCreateRecursive(Grid<char>& board, string& word, Grid<bool>& visited, point first, int index) {
    if (index == word.size()) {
        paintCubes(visited, true);
        pause(60);
        paintCubes(visited, false);
        return true;
    }
    Vector<point> neigh = getNeighbours(board, word[index], visited, first);
    cout << neigh.size() << endl;
    for (int i = 0; i < neigh.size(); i++) {
        if (visited[neigh[i].y][neigh[i].x]) continue;
        visited[neigh[i].y][neigh[i].x] = true;

        if (possibleToCreateRecursive(board, word, visited, neigh[i], index + 1)) {

            return true;
        }
        visited[neigh[i].y][neigh[i].x] = false;
    }
    return false;
}
Vector<point > getFirstLetter(Grid<char>& board, string& word) {
    Vector<point > ans;
    for (int i = 0; i < board.numRows(); i++) {
        for (int j = 0; j < board.numRows(); j++) {
            if (tolower(board[j][i]) == tolower(word[0])) {
                ans += point(i, j);
            }
        }
    }
    return ans;
}
bool possibleToCreate(Grid<char>& board, string& word) {
    if (word.size() > 16)return false;
    Grid<bool> visited(board.numCols(), board.numCols());
    Vector<point > firstLetters = getFirstLetter(board, word);

    for (int i = 0; i < firstLetters.size(); i++) {
        visited[firstLetters[i].y][firstLetters[i].x] = true;
        if (possibleToCreateRecursive(board, word, visited, firstLetters[i], 1)) {
            return true;
        }
        visited[firstLetters[i].y][firstLetters[i].x] = false;

    }
    return false;
}
void playersTurn(Grid<char>& board, Lexicon& lex, Set<string>& guessedWords) {
    while (true) {
        string word = getLine("Enter a word :");
        if (word.size() == 0)break;
        if (word.size() < 4) cout << " Word has to be at least 4 characters long!" << endl;
        else if (!lex.contains(word)) cout << "That's not a word!" << endl;
        else if (guessedWords.contains(word)) cout << "You have already guessed that word" << endl;
        else if (possibleToCreate(board, word)) {
            guessedWords.add(word);
            recordWordForPlayer(word, HUMAN);
        }
        else {
            cout << "You cannot make this word!" << endl;
        }
    }
}
void getboard(Grid<char>& board) {
    while (true) {
        string ans = getLine("Would you like to force a board configuration?");
        if (ans == "yes") {
            string config = getConfig(board.numCols() * board.numRows());
            fillBoardWithConfig(board, config);
            break;
        }
        else if (ans == "no") {
            Vector<string> dices;
            if (wantsCubeConfig()) {
                getCubeConfig(dices, board.numCols() * board.numRows());
            }
            else {
                if (board.numCols() == 4) {
                    for (string cube : STANDARD_CUBES) dices.add(cube);
                }
                else {
                    for (string cube : BIG_BOGGLE_CUBES) dices.add(cube);
                }

            }
            fillBoard(board, dices);
            break;
        }
        else cout << "Please enter YES on NO!" << endl;
    }
}
void fillBoardWithConfig(Grid<char>& board, string& config) {
    for (int i = 0; i < config.size(); i++) {
        board[i / board.numCols()][i % board.numCols()] = tolower(config[i]);
        labelCube(i / board.numCols(), i % board.numCols(), tolower(config[i]));
    }
}
void fillBoard(Grid<char>& board, Vector<string>& dices) {
    for (int i = 0; i < dices.size(); i++) {
        swap(dices[randomInteger(0, dices.size() - 1)], dices[i]);
    }
    for (int i = 0; i < dices.size(); i++) {
        board[i / board.numCols()][i % board.numCols()] = tolower(dices[i][randomInteger(0, 5)]);
        labelCube(i / board.numCols(), i % board.numCols(), tolower(dices[i][randomInteger(0, 5)]));
    }
}
void  getCubeConfig(Vector<string>& dices, int size) {
    cout << "Type in " + to_string(size * size) + " strings consisting only from 6 characters" << endl;
    for (int i = 0; i < size; i++) {
        string dice = getLine("enter the side of a cube # " + to_string(dices.size() + 1));
        if (dice.length() != 6) {
            cout << "Enter a 6 character string!" << endl;
            size++;
        }
        else dices.add(dice);
    }
}
bool wantsCubeConfig() {
    while (true) {
        string ans = getLine("Would you like to provide your own cube configuration?");
        if (ans == "yes") {
            return true;
        }
        else if (ans == "no") {
            return false;
        }
        else {
            cout << "Please enter YES on NO!" << endl;
        }
    }
}
string getConfig(int size) {
    string config = "";
    while (true) {
        config = getLine("Enter a  " + to_string(size) + " length string:");
        if (config.length() < size) cout << "Given string is too short" << endl;
        else if (config.length() > size) cout << "Given string is too large" << endl;
        else return config;
    }
}
int getSize() {
    while (true) {
        string ans = getLine("Would you like to play Big Boggle?");
        if (ans == "yes") {
            return 5;
        }
        else if (ans == "no") {
            return 4;
        }
        else {
            cout << "Please enter YES on NO!" << endl;
        }
    }
}
/*
 * Function: welcome
 * Usage: welcome();
 * -----------------
 * Print out a cheery welcome message.
 */
void welcome() {
    cout << "Welcome!  You're about to play an intense game ";
    cout << "of mind-numbing Boggle.  The good news is that ";
    cout << "you might improve your vocabulary a bit.  The ";
    cout << "bad news is that you're probably going to lose ";
    cout << "miserably to this little dictionary-toting hunk ";
    cout << "of silicon.  If only YOU had a gig of RAM..." << endl << endl;
}
/*
 * Function: giveInstructions
 * Usage: giveInstructions();
 * --------------------------
 * Print out the instructions for the user.
 */
void giveInstructions() {
    cout << endl;
    cout << "The boggle board is a grid onto which I ";
    cout << "I will randomly distribute cubes. These ";
    cout << "6-sided cubes have letters rather than ";
    cout << "numbers on the faces, creating a grid of ";
    cout << "letters on which you try to form words. ";
    cout << "You go first, entering all the words you can ";
    cout << "find that are formed by tracing adjoining ";
    cout << "letters. Two letters adjoin if they are next ";
    cout << "to each other horizontally, vertically, or ";
    cout << "diagonally. A letter can only be used once ";
    cout << "in each word. Words must be at least four ";
    cout << "letters long and can be counted only once. ";
    cout << "You score points based on word length: a ";
    cout << "4-letter word is worth 1 point, 5-letters ";
    cout << "earn 2 points, and so on. After your puny ";
    cout << "brain is exhausted, I, the supercomputer, ";
    cout << "will find all the remaining words and double ";
    cout << "or triple your paltry score." << endl << endl;
    cout << "Hit return when you're ready...";

    cout << endl;
}








