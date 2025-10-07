/*
* Name: Shlok Shinde
* Date: 08/31/25
* CS202 - Lab1: moonglow.cpp
* Overview: This program reads a student’s exam file in Moonglow’s format, adds up all the numbers, averages the numbers after any AVERAGE sections, and keeps track of the student’s name from NAME.
*/

#include <iostream>

using namespace std;

int main(){
	
	string word = "";
	string studentName = "";		
	double total = 0;	
	double average = 0;
	double num = 0;
	int counter = 0;	


	do{ // run this code while its not the end of the file
		if(cin >> num) // if its a number then add it to the total
			total += num;

		else{
			cin.clear(); // if its not a number then clear the fail state
			cin >> word; // go through the file
			
			if(word == "NAME") // if the word is NAME then studentName = the next word after NAME
				cin >> studentName;

			else if(word == "AVERAGE"){ // if the word is AVERAGE then keep adding all numbers after average and increment the counter to do (sum/amount of numbers)
				while(cin >> num){
					average += num;
					counter++;
				}
				if(counter != 0){
					average /= counter;
					total += average; 
					counter = 0; // reset counter and average
					average = 0;
				}
			}
		}
	} while(!cin.eof()); // stop if it is the end of the file

	cout << studentName << " " << total << endl; // print out student name and total
	
	return 0;
}
