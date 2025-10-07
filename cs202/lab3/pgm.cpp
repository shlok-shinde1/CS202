/* Name: Shlok Shinde
 * Netid: sshinde5
 * Date: 9/14/25
 * CS202 - Lab 3 pgm.cpp
 * Overview: This program defines a pgm class for reading, writing, and manupulating pgm images.
*/

#include "pgm.hpp"
#include <cstdio>
#include <cstdlib>
#include <string>
#include <sstream>
#include <vector>
#include <iostream>
#include <fstream>
using namespace std;

// reads a pgm file and stores pixel values in the pixels matrix
bool Pgm::Read(const std::string &file)
{
  ifstream fin;
  string s;	
  size_t i, j, r, c, v;

  fin.open(file.c_str());
  if (fin.fail()) return false;
  
  if (!(fin >> s) || s != "P2") return false; // check header
  if (!(fin >> c) || c <= 0) return false; // check width
  if (!(fin >> r) || r <= 0) return false; //check heigth
  if (!(fin >> i) || i != 255) return false; // check max grayscale value

  Pixels.resize(r);
  for (i = 0; i < r; i++) {
    Pixels[i].clear();
    for (j = 0; j < c; j++) {
      if (!(fin >> v) || v > 255) return false; // validate the pixel
      Pixels[i].push_back(v);
    }
  }
  if (fin >> s) return false; // check if ended
  fin.close();
  return true;
}

// writes the pixels matrix to a pgm file in the correct format
bool Pgm::Write(const std::string &file) const {
	ofstream ofs;
	size_t pixelValue = 0;
	size_t totalPixels = 0;

	ofs.open(file.c_str());
	if(!ofs || Pixels.size() == 0) return false;
	
	pixelValue = Pixels[0][0];
	totalPixels = Pixels.size() * Pixels[0].size();
	
	ofs << "P2" << endl;
	ofs << Pixels[0].size() << " " << Pixels.size() << endl;
	ofs << 255 << endl;

	// write pixels (20 values per line)
	for(size_t i = 1; i < totalPixels; i++){
		if(i % 20 != 0)
			ofs << pixelValue << " ";
		else
			ofs << pixelValue << "\n";
		
		pixelValue = Pixels[i / Pixels[0].size()][i % Pixels[0].size()];
	}
	ofs << pixelValue << "\n";
	ofs.close();
	return true;
}

// creates a new pixels matrix with given size and pixel value
bool Pgm::Create(size_t r, size_t c, size_t pv){
	if(c == 0 || r == 0 || pv > 255) return false;

	Pixels.resize(r, vector<int>(c, 0)); // fill with the given value
	for(size_t i = 0; i < Pixels.size(); i++){
		for(size_t j = 0; j < Pixels[i].size(); j++){
			Pixels[i][j] = pv;
		}
	}
	return true;
}

// rotates the image 90 degrees clockwise
bool Pgm::Clockwise(){
	if(Pixels.size() == 0) return false;
	
	size_t row = Pixels.size();
	size_t col = Pixels[0].size();
	vector <vector <int> > temp = Pixels;

	Pixels = vector <vector <int> > (col, vector<int>(row));
	for(size_t i = 0; i < row; i++){
		for(size_t j = 0; j < col; j++){
			Pixels[j][row-1-i] = temp[i][j]; // rotate the position of the pgm
		}
	}
	return true;
}

// rotates the image 90 degrees counterclockwise
bool Pgm::Cclockwise(){
	if(Pixels.size() == 0) return false;

	size_t row = Pixels.size();
	size_t col = Pixels[0].size();
	vector <vector <int> > temp = Pixels;

	Pixels = vector <vector <int> > (col, vector<int> (row));
	for(unsigned int i = 0; i < row; i++){
		for(unsigned int j = 0; j < col; j++)
			Pixels[col-1-j][i] = temp[i][j]; // rotate the position of the pgm the other way 
	}
	return true;
}

// adds a border of width w with pixel value pv
bool Pgm::Pad(size_t w, size_t pv){
	if(Pixels.size() == 0 || pv >= 255) return false;

	size_t oldRow = Pixels.size();
	size_t oldCol = Pixels[0].size();
	size_t newRow = oldRow + 2*w;
	size_t newCol = oldCol + 2*w;
	vector <vector <int> > temp = Pixels;
	bool prev_pv = false;
	bool next_0 = false;
		
	Pixels = vector < vector <int> > (newRow, vector<int> (newCol)); // expand the canvas

	for(unsigned int i = 0; i < newRow; i++){
		for(unsigned int j = 0; j < newCol; j++){
			if(i == w && j == w){
				for(size_t a = w; a < w + oldRow; a++){
					for(size_t b = w; b < w + oldCol; b++)
						Pixels[a][b] = temp[a-w][b-w];
					for(size_t c = 0; c < w; c++)
						Pixels[a][c + w + oldCol] = pv;
					for(size_t d = 0; d < w; d++)
						Pixels[a+1][d] = pv;
				}
			}
			else if(Pixels[i][j] == 0){
				next_0 = (j < (newCol-2) && Pixels[i][j+1] == 0 && Pixels[i][j+2] == 0);
				prev_pv = (j >= 2 && (unsigned int)Pixels[i][j-1] == pv && (unsigned int)Pixels[i][j-2] == pv);
				
				if(next_0 && prev_pv)
					Pixels[i][j] = pv;
				else if(i < w || i >= newRow-w)
					Pixels[i][j] = pv;
				else if(i == w){
					for(size_t e = 0; e < w; e++)
						Pixels[i][e] = pv;
				}				
			}
		}
	}
	return true;
}

// tiles the image into r x c panels
bool Pgm::Panel(size_t r, size_t c){
	if(Pixels.size() == 0 || r == 0 || c == 0) return false;
	
	size_t newRow = r * Pixels.size();
	size_t newCol = c * Pixels[0].size();
	vector <vector <int> > temp = Pixels;

	Pixels = vector <vector <int> > (newRow, vector<int> (newCol));
	for(size_t i = 0; i < newRow; i++){
		for(size_t j = 0; j < newCol; j++){
			Pixels[i][j] = temp[i % temp.size()][j % temp[0].size()]; // repeat pattern
		}
	}
	return true;
}

// crops the image from (r,c) to the given size (rows x cols)
bool Pgm::Crop(size_t r, size_t c, size_t rows, size_t cols){
	if(Pixels.size() == 0 || Pixels.size() < (r+rows) || Pixels[0].size() < (c+cols))
		return false; 

	vector <vector <int> > temp = Pixels;
	Pixels = vector <vector <int> > (rows, vector<int> (cols));

	for(size_t i = 0; i < Pixels.size(); i++){
		for(size_t j = 0; j < Pixels[0].size(); j++){
			Pixels[i][j] = temp[r+i][c+j]; // copy the submatrix
		}
	}
	return true;
}

