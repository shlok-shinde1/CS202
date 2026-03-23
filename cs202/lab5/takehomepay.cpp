/* Student Name: Shlok Shinde
 * Net ID: 000725885
 * Program: takehomepay.cpp
 * Overview: This program takes in the users yearly salary and calculates all the taxes applied and outputs the after tax pay	*/
#include <iostream>
#include <iomanip>

using namespace std;

	const double minimun_wage = 15080;

int main () {
	
	double yearly_salary;
	
	cout << "Enter a salary: $";
	
	cin >> yearly_salary;
	double salary = yearly_salary; // set salary to yearly salary to keep original salary
	
	if (salary <= minimun_wage) {
		cerr << "This is less than minimum wage for a yearly salary." << endl;
		return 1;
	} // checks for a failure so it doesn't go go through the whole code and it exsits


	cout << string(35, '-') << endl; // keeps the salary entered seperate from the labels below
	
	cout << fixed << setprecision(2); // keeps the output to 2 decimals places, easy to read
	
	cout << left << setw(25) << "Yearly Salary:" << right << "$" << setw(9) << salary << endl; 
	
	double social_security = salary * 0.062; // finds the social security tax

	double medicare = salary * 0.0145; // finds the social security tax


	cout << left << setw(25) << "Social Security Tax: "  << right << "$" << setw(9)  << social_security << endl;

	cout << left << setw(25) << "Medicare Tax: "  << right << "$" << setw(9) << medicare << endl;

	double tax = 0.0; // keeps track of total taxes 
	
	// calculates the income tax. The tax is mutually exclusive.
	if (salary > 539900) {
		tax += (salary - 539900) * 0.37;
		salary = 539900;
	}
	if (salary > 215950 && salary <= 539900){
		tax += (salary - 215950) * 0.35;
		salary = 215950;
	}
	if (salary > 170050 && salary <= 215950){
		tax += (salary - 170050) * 0.32;
		salary = 170050;
	}
	if (salary > 89075 && salary <= 170050){
		tax += (salary - 89075) * 0.24;
		salary = 89075;
	}
	if (salary > 41775 && salary <= 89075){
		tax += (salary - 41775) * 0.22;
		salary = 41775;
	}
	if (salary > 10275 && salary <= 41775){
		tax += (salary - 10275) * 0.12;
		salary = 10275;
	}
	if (salary <= 10275){	
		tax += 0.10 * salary;
	}
	cout << left << setw(25) << "Income Tax: " << right << "$" << setw(9) << tax << endl;

	cout << string(35, '-') << endl; // separates the taxes from the take home and monthly pay

	double total_tax = tax + medicare + social_security;

	double take_home = yearly_salary - total_tax; // finds the final salary that you take home
	double monthly_take = take_home / 12; // final monthly pay

	cout << left << setw(25) << "Take Home Salary: " << right << "$" << setw(9) << take_home << endl;
	
	cout << left << setw(25) << "Monthly Take Home Pay: " << right << "$" << setw(9) << monthly_take << endl;
	
	return 0;




}	
