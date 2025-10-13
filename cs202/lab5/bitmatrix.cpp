/* Name: Shlok Shinde
 * Netid: sshinde5
 * Date: 10/13/2025
 * CS202 - Lab 5
 * Program: bitmatrix.cpp
 * Overview: This code implements a bitmatrix class for creating and manipulating binary matrics, including operations like addition, multiplication, and inversion. It also includes a hash table system to store and retrieve bitmatrices by key.
 */
 
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <cstdio>
#include <algorithm>
#include "bitmatrix.hpp"
using namespace std;

// constructor: makes a bitmatrix with given rows and cols, filled with '0'
Bitmatrix::Bitmatrix(int rows, int cols){
	(void) rows;
	(void) cols;
	string r = "Bad rows";
	string c = "Bad cols";
	string z;
	
	// throw errors for invalid sizes
	if(rows <= 0)
		throw(r);
	if(cols <= 0)
		throw(c);

	// create a row of zeroes
	z = string(cols, '0');
	
	// fill all rows with zero strings
	if(rows > 0 && cols > 0){
		M.resize(rows);
		for(int i = 0; i < rows; i++){
			M.at(i) = z;
		}
	}
}

// constructor: reads a bitmatrix from a text file of 0s and 1s
Bitmatrix::Bitmatrix(const string &fn){
	(void) fn;
	ifstream fin;
	string row;
	string newRow;
	string noOpen = "Can't open file";
		
	// try opening the file
	fin.open(fn.c_str());
	if(fin.fail())
		throw(noOpen);

	// read line by line, keeping only 0s and 1s
	do{
		getline(fin, row);	
		if(row != ""){
			for(unsigned int i = 0; i < row.size(); i++){
				if(row[i] == '0' || row[i] == '1')
					newRow += row[i];
			}
			M.push_back(newRow);
			newRow = "";
		}
	} while(!fin.eof());
	fin.close();
}

// makes a deep copy of the current bitmatrix
Bitmatrix *Bitmatrix::Copy() const {
	Bitmatrix *copy = new Bitmatrix(M.size(), M.at(0).size());
	copy->M = this->M;
	return copy;
}

// writes the bitmatrix to a file
bool Bitmatrix::Write(const string &fn) const {
	(void) fn;
	ofstream ofs;
	ofs.open(fn.c_str());
	if(!ofs)
		return false;

	// output each row to the file
	for(unsigned int r = 0; r < M.size(); r++){
		ofs << M.at(r) << endl; 
	}
	ofs.close();
	return true;
}

// prints the bitmatrix with optional column grouping width
void Bitmatrix::Print(size_t w) const {
	(void) w;
	if(M.size() != 0){
		for(unsigned int r = 0; r < M.size(); r++){
			if(w <= 0 || w >= M.at(r).size())
				printf("%s\n", M.at(r).c_str());
			else{
				printf("%s ", M.at(r).substr(0, w).c_str());
				for(unsigned int i = w; i < M.at(r).size(); i++){
					if(i % w == 0){
						if((M.at(r).size() - i) <= w)
							printf("%s\n", M.at(r).substr(i).c_str());
						else
							printf("%s ", M.at(r).substr(i, w).c_str());
					}
				}
			}
			// adds spacing between blocks
			if(w != 0 && ((r+1) % w == 0)){	
				if(M.size() % w != 0 || r != M.size()-1)
					printf("\n");
			}
		}
	}
}

// saves the bitmatrix as a pgm image with scaling and borders
bool Bitmatrix::PGM(const string &fn, int p, int border) const	{
	(void) fn;
	(void) p;
	(void) border;
	ofstream ofs;
	ofs.open(fn.c_str());
	if(!ofs || M.size() == 0)
		return false;

	size_t oldRow = M.size();
	size_t oldCol = M.at(0).size();
	size_t newRow = oldRow*p + border*(oldRow+1);
	size_t newCol = oldCol*p + border*(oldCol+1);
	
	string zeroes(newCol, 'b');
	vector <string> temp(newRow, zeroes);
	int rowCounter = 0;
	int colCounter = 0;

	// header for pgm format
	ofs << "P2" << endl;
	ofs << newCol << " " << newRow << endl;
	ofs << 255 << endl;

	// create image grid, apply scaling and border
	if(border > 0){
		for(unsigned int r = border; r < newRow; r+=(border+p)){
			for(unsigned int c = border; c < newCol; c+=(border+p)){
				for(int a = 0; a < p; a++){
					for(int b = 0; b < p; b++){
						temp[r+a][c+b] = M[rowCounter][colCounter];
					}
				}
				colCounter++;
			}
			rowCounter++;
			colCounter = 0;
		}
	}
	else{
		for(unsigned int r = 0; r < newRow; r+=p){
			for(unsigned int c = 0; c < newCol; c+=p){
				for(int a = 0; a < p; a++){
					for(int b = 0; b < p; b++){
						temp[r+a][c+b] = M[rowCounter][colCounter];
					}
				}
				colCounter++;
			}
			rowCounter++;
			colCounter = 0;
		}
	}

	// write pixel values to file
	for(unsigned int i = 0; i < temp.size(); i++){
		for(unsigned int j = 0; j < temp.at(0).size(); j++){
			if(temp[i][j] == '0')
				ofs << "255" << " ";
			else if(temp[i][j] == '1')
				ofs << "100" << " ";
			else if(border > 0)
				ofs << "0" << " ";
		}
		ofs << endl << endl;
	}
	return true;
}

// returns number of rows
int Bitmatrix::Rows() const{
	return M.size();
}

// returns number of columns
int Bitmatrix::Cols() const{
	return M.at(0).size();
}

// returns value at a given cell, or 'x' if invalid
char Bitmatrix::Val(int row, int col) const{
	(void) row;
	(void) col;

	if((unsigned int)row >= M.size() || (unsigned int)col >= M.at(0).size())
		return 'x';
	else
		return M[row][col];
}

// sets a bit to 0 or 1 at a given position
bool Bitmatrix::Set(int row, int col, char val){
	(void) row;
	(void) col;
	(void) val;
	if((unsigned int)row >= M.size() || (unsigned int)col >= M.at(0).size())
		return false;
	
	if(val == 0 || val == '0')
		M[row][col] = '0';
	else if(val == 1 || val == '1')
		M[row][col] = '1';
	else
		return false;
  
	return true;
}

// swaps two rows in the matrix
bool Bitmatrix::Swap_Rows(int r1, int r2){
	(void) r1;
	(void) r2;
	string holder;
	if((size_t) r1 >= M.size() || (size_t) r2 >= M.size())
		return false;
	else{
		holder = M.at(r1);
		M.at(r1) = M.at(r2);
		M.at(r2) = holder;
	}
	return true;
}

// adds r2 into r1 (mod 2 addition)
bool Bitmatrix::R1_Plus_Equals_R2(int r1, int r2){
	(void) r1;
	(void) r2;
	int r1Char = 0;
	int r2Char = 0;
	stringstream ss;
	if((size_t) r1 >= M.size() || (size_t) r2 >= M.size())
		return false;
	else{
		for(unsigned int i = 0; i < M.at(r1).size(); i++){
			ss.clear();			
			ss << M[r1][i];
			ss >> r1Char;
			ss.clear();
			ss << M[r2][i];
			ss >> r2Char;

			if((r1Char + r2Char) % 2 == 0)
				M[r1][i] = '0';
			else
				M[r1][i] = '1';

			r1Char = 0;
			r2Char = 0;
		}
	}
	return true;
}

// adds two bitmatrices together using mod 2 arithmetic
Bitmatrix *Sum(const Bitmatrix *a1, const Bitmatrix *a2){
	(void) a1;
	(void) a2;
	stringstream ss;
	Bitmatrix *bm;
	int a1Char = 0;
	int a2Char = 0;

	if(a1->Rows() != a2->Rows() && a1->Cols() != a2->Cols())
		return NULL;
	
	bm = new Bitmatrix(a1->Rows(), a1->Cols());
	
	for(int r = 0; r < a1->Rows(); r++){
		for(int c = 0; c < a1->Cols(); c++){
			ss.clear();
			ss << a1->Val(r, c);
			ss >> a1Char;
			ss.clear();
			ss << a2->Val(r, c);
			ss >> a2Char;

			if((a1Char + a2Char) % 2 == 0)
				bm->Set(r, c, '0');
			else
				bm->Set(r, c, '1');

			a1Char = 0;
			a2Char = 0;
		}
	}
	return bm;
}

// multiplies two bitmatrices using mod 2 multiplication
Bitmatrix *Product(const Bitmatrix *a1, const Bitmatrix *a2){
	(void) a1;
	(void) a2;
	stringstream ss;
	Bitmatrix *bm;
	int a1Char = 0;
	int a2Char = 0;
	int product = 0;
	if(a1->Cols() != a2->Rows())
		return NULL;

	bm = new Bitmatrix(a1->Rows(), a2->Cols());
	
	for(int r = 0; r < a1->Rows(); r++){	
		for(int bmCol = 0; bmCol < a2->Cols(); bmCol++){	
			for(int c = 0; c < a2->Rows(); c++){	
				ss.clear();
				ss << a1->Val(r, c);
				ss >> a1Char;
				ss.clear();
				ss << a2->Val(c, bmCol);
				ss >> a2Char;

				product = product + (a1Char * a2Char);
				a1Char = 0;
				a2Char = 0;
			}
			if(product % 2 == 0)
				bm->Set(r, bmCol, '0');
			else
				bm->Set(r, bmCol, '1');
			
			product = 0;
		}
	}
	return bm;
}

// makes a smaller bitmatrix with only selected rows
Bitmatrix *Sub_Matrix(const Bitmatrix *a1, const vector <int> &rows){
	(void) a1;
	(void) rows;
	if(rows.size() == 0)
		return NULL;

	Bitmatrix *bm = new Bitmatrix(rows.size(), a1->Cols());

	for(unsigned int r = 0; r < rows.size(); r++){
		if(rows[r] < 0 || rows[r] >= a1->Rows())
			return NULL;
		for(int c = 0; c < a1->Cols(); c++)
			bm->Set(r, c, a1->Val(rows[r], c));
	}
	return bm;
}

// calculates the inverse of a bitmatrix using gaussian elimination
Bitmatrix *Inverse(const Bitmatrix *m){
	(void) m;
	Bitmatrix *inv = new Bitmatrix(m->Rows(), m->Cols());
	Bitmatrix *bm = m->Copy();
	int addToRow = 0;
	int lastRow = m->Cols()-1;

	// check if square matrix
	if(bm->Rows() != bm->Cols()){
		return NULL;
	}

	// start with identity matrix for inversion
	for(int i = 0; i < inv->Rows(); i++){
		for(int j = 0; j < inv->Cols(); j++){	
			if(i == j)
				inv->Set(i, j, '1');
			else
				inv->Set(i, j, '0');
		}
	}

	// forward elimination to get upper triangle
	for(int r = 0; r < bm->Rows(); r++){
		if(bm->Val(r, r) != '1'){
			for(int a = 1; a < bm->Rows() - r; a++){
				if(bm->Val(r+a, r) == '1'){
					addToRow = a;
					break;
				}
			}
			if(addToRow == 0)
				return NULL;	
			else{
				bm->Swap_Rows(r, r+addToRow);
				inv->Swap_Rows(r, r+addToRow);
			}
		}
		for(int b = 1; b < bm->Rows()-r; b++){
			if(bm->Val(r+b, r) == '1'){
				bm->R1_Plus_Equals_R2(r+b, r);
				inv->R1_Plus_Equals_R2(r+b, r);
			}
		}
	}

	// back substitution to reduce to identity
	for(int row = bm->Rows()-1; row >= 0; row--){
		while(lastRow > row){
			if(bm->Val(row, lastRow) == '1'){
				bm->R1_Plus_Equals_R2(row, lastRow);
				inv->R1_Plus_Equals_R2(row, lastRow);
			}
			lastRow--;
		}
		lastRow = bm->Cols()-1;
	}

	// final check for identity form
	for(int y = 0; y < bm->Rows(); y++){
		for(int z = 0; z < bm->Cols(); z++){
			if(y == z && bm->Val(y, z) != '1')
				return NULL;
			else if(y != z && bm->Val(y, z) != '0')
				return NULL;
		}
	}
	return inv;
}

// constructor for bitmatrix hash table
BM_Hash::BM_Hash(int size){
	(void) size;
	string err = "Bad size";
	if(size <= 0)
		throw(err);
	Table.resize(size);
}

// stores a bitmatrix in the hash table under a key
bool BM_Hash::Store(const string &key, Bitmatrix *bm){
	(void) key;	
	(void) bm;
	unsigned int hash;

	HTE entry;
	entry.key = key;
	entry.bm = bm;
	
	// djb2 hash algorithm
	hash = 5381;
	for(size_t i = 0; i < key.size(); i++){
		hash = (hash << 5) + hash + key[i];
	}		
	hash = hash % Table.size();

	// check if key already exists
	for(unsigned int j = 0; j < Table.size(); j++){
		for(unsigned int k = 0; k < Table[j].size(); k++){
			if(Table[j][k].key == key)
				return false;
		}
	}

	Table[hash].push_back(entry);
	return true;
}

// retrieves a bitmatrix from the hash table by key
Bitmatrix *BM_Hash::Recall(const string &key) const{
	(void) key;
	for(unsigned int i = 0; i < Table.size(); i++){
		for(unsigned int j = 0; j < Table[i].size(); j++){
			if(Table[i][j].key == key)
				return Table[i][j].bm;
		}
	}
	return NULL;
}

// returns all key-bitmatrix pairs in the table
vector <HTE> BM_Hash::All() const{
	vector <HTE> rv;
	for(unsigned int i = 0; i < Table.size(); i++){
		for(unsigned int j = 0; j < Table[i].size(); j++){
			rv.push_back(Table[i][j]);
		}
	}
	return rv;
}

