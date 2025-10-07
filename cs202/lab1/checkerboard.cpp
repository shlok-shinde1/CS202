/*
* Name: Shlok Shinde
* Date: 08/31/2025
* CS202 - Lab1 Checkerboard
* Overview: This program reads five parameters from input and generates a generalized checkerboard. Each character is printed as a W x W square to form the expanded grid.
*/

#include <iostream>

using namespace std;

int main()
{

	int R, C, CS, W;
	char SC;

	if (!(cin >> R >> C >> SC >> CS >> W)) { // if too few or invalid arguments are given then display cerr.
		cerr << "usage: checkerboard  - stdin should contain R, C, SC, CS and W" << endl;
		return 1;
	}

	if (R <= 0 || C <= 0 || CS <= 0 || W <= 0) { // if the parameters are less than or equal to 0 then fail silently.
		return 0;
	}

	if (int(SC) + CS > 127) { // if ASCII value of starting character plus the cycle size is more than 127, fail silently.
		return 0;
	}


	for (int row = 0; row < R; row++) { // loop through the rows
		for (int width = 0; width < W; width++) { // loop through the rows as many times as the width
			for (int col = 0; col < C; col++) { // loop through the columns
				char ch = SC + (row + col) % CS; // set ch to the correct character from the starting character
				for (int repeatCol = 0; repeatCol < W; repeatCol++) { // repeat the character as many times as the width
					cout << ch; 
				}
			}
			cout << endl; // end of row
		}
	}


	return 0;


}
