/*
 * File: InverseGenetics.cpp
 * --------------------------
 * Name: [TODO: enter name here]
 * Section: [TODO: enter section leader here]
 * This file is the starter project for the Inverse Genetics problem
 * on Assignment #3.
 * [TODO: extend the documentation]
 */

#include <iostream>
#include <string>
#include <fstream>
#include "set.h"
#include "map.h"
#include "console.h"
#include "simpio.h"
using namespace std;

/* Function: listAllRNAStrandsFor(string protein,
 *                                Map<char, Set<string> >& codons);
 * Usage: listAllRNAStrandsFor("PARTY", codons);
 * ==================================================================
 * Given a protein and a map from amino acid codes to the codons for
 * that code, lists all possible RNA strands that could generate
 * that protein
 */
void listAllRNAStrandsFor(string protein, Map<char, Set<string> >& codons);
// This recursive method Generates all possible varieties and print them
void printAllRNA(string protein, Map<char, Set<string> >& codons, string &cod);


/* Function: loadCodonMap();
 * Usage: Map<char, Lexicon> codonMap = loadCodonMap();
 * ==================================================================
 * Loads the codon mapping table from a file.
 */
Map<char, Set<string> > loadCodonMap();

int main() {
    Map<char, Set<string> > codons = loadCodonMap();
    string protein = getLine("Enter protein name : ");
    listAllRNAStrandsFor(protein, codons);

    return 0;
}

void listAllRNAStrandsFor(string protein, Map<char, Set<string> >& codons) {
    string cod = "";
    printAllRNA(protein, codons, cod);
}


void printAllRNA(string protein, Map<char, Set<string> >& codons, string& cod) {
    if (protein.size()==0) {
        cout <<"  " << cod << endl;
        return;
    }
    foreach (string s in codons[protein[0]])
    {
        cod += s;
        printAllRNA(protein.substr(1), codons, cod);
        cod = cod.substr(0, cod.size() - 3);
    }
}




    



/* You do not need to change this function. */
Map<char, Set<string> > loadCodonMap() {
    ifstream input("codons.txt");
    Map<char, Set<string> > result;

    /* The current codon / protein combination. */
    string codon;
    char protein;

    /* Continuously pull data from the file until all data has been
     * read.
     */
    while (input >> codon >> protein) {
        result[protein] += codon;
    }

    return result;
}
