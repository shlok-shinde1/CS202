/*
* Name: Shlok Shinde
* Date: 08/25/2025
* CS202 - Lab0
* Overview: This program reads a map from standard input and calculates the total ounces of gold it contains. ('A' = 1 oz, 'B' = 2 oz, ... 'Z' = 26 oz) (Ignores '.' and '-')
*/


#include <iostream>
#include <string>

using namespace std;

int main() {
    int total = 0;	// running total of ounces
    string line;	// holds each row while reading from cin 

    while (getline(cin, line)) {
        for (char c : line) {
            if (c >= 'A' && c <= 'Z') { // check if the character c is an uppercase letter between A and Z
                total += (c - 'A' + 1); // convert letter to gold value by subtracting c's ASCII value from 'A's ASCII value and adding one to find the total oz  
            }
            // ignore '.' and '-'
        }
    }

    cout << total << endl; //output the total ounces of gold found
    return 0;

}

