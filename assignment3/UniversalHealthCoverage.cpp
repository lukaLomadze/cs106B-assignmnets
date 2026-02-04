/*
 * File: UniversalHealthCoverage.cpp
 * ----------------------
 * Name: [TODO: enter name here]
 * Section: [TODO: enter section leader here]
 * This file is the starter project for the UniversalHealthCoverage problem
 * on Assignment #3.
 * [TODO: extend the documentation]
 */
#include <iostream>
#include <string>
#include "set.h"
#include "vector.h"
#include "console.h"
using namespace std;

/* Function: canOfferUniversalCoverage(Set<string>& cities,
 *                                     Vector< Set<string> >& locations,
 *                                     int numHospitals,
 *                                     Vector< Set<string> >& result);
 * Usage: if (canOfferUniversalCoverage(cities, locations, 4, result)
 * ==================================================================
 * Given a set of cities, a list of what cities various hospitals can
 * cover, and a number of hospitals, returns whether or not it's
 * possible to provide coverage to all cities with the given number of
 * hospitals.  If so, one specific way to do this is handed back in the
 * result parameter.
 */
bool canOfferUniversalCoverage(Set<string>& cities,
                               Vector< Set<string> >& locations,
                               int numHospitals,
                               Vector< Set<string> >& result);

// This recursive method tries locations subsequences to find out if there is max numHospital sized subsequence which covers all cities
bool offerCoverages(Set<string>& cities, Vector< Set<string> >& locations, int numHospitals, Vector< Set<string> >& result, int count);

// This method checks if the sequence covers all the cities
bool coversAll(Set<string>& cities, Vector< Set<string> >& result);

void start();

int main() {
    

    start();

   
    return 0;
}

void start() {
Set<string> cities;
    cities+= "a","b","c","d","e","f";
   
    Vector< Set<string> > locations;
    Set<string> a;
    a += "a","b","c";
    locations.add(a);
    Set<string> b;
    b += "a","d","c";
    locations.add(b);
    Set<string> c;
    c += "f","b";
    locations.add(c);
    Set<string> d;
    d += "e","f","c";
    locations.add(d);

    int numHospitals = 3;
    Vector< Set<string> > result;

cout << canOfferUniversalCoverage(cities, locations, numHospitals, result) << endl;
cout << result.toString() << endl;
}




bool canOfferUniversalCoverage(Set<string>& cities,
                                Vector< Set<string> >& locations,
                                int numHospitals,
                                Vector< Set<string> >& result) {
  
    bool canCover = offerCoverages(cities, locations, numHospitals, result,0);
    if (!canCover) result.clear();
    return canCover;
}



bool offerCoverages(Set<string>& cities, Vector< Set<string> >& locations, int numHospitals, Vector< Set<string> >& result, int count){
    if (result.size() == numHospitals) {
        if (coversAll(cities, result)) {
                 
               return true;
        }else {
               
                return false;  
         } 
    }

    if (count == locations.size()) {
        return false;
    }

    bool without = offerCoverages(cities, locations, numHospitals , result, count + 1);
    if (without)return true;
     result += locations[count];
    bool with=  offerCoverages(cities, locations, numHospitals, result,  count + 1);
    if (with)return true;
    result.remove(result.size()-1);

   return false;
}


bool coversAll(Set<string>& cities, Vector< Set<string> >& result) {
    Set<string> sum;
    foreach(Set<string> i in result)sum += i;
    if (sum == cities) return true;
    return false;
}