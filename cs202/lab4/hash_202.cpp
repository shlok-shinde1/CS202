/* Name: Shlok Shinde
 * Netid: sshinde5
 * Date: 9/21/25
 * CS202 - Lab 4 hash_202.cpp
 * Overview: This code creates a table to store pairs of keys and values so you can quickly add, find, and print them. It also handles conflicts when two keys try to go in the same spot and keeps track of how many steps it takes to find items.
*/

#include "hash_202.hpp"
#include <sstream>
#include <cstdio>
using namespace std;

// initializes the hash table with given size, hash function, and collision strategy
string Hash_202::Set_Up(size_t table_size, const std::string &fxn, const std::string &collision){
    (void) table_size;
    (void) fxn;
    (void) collision;
    Nkeys = 0;
    Nprobes = 0;

    if (!Keys.empty()) return "Hash table already set up"; // table already initialized
    if (table_size == 0) return "Bad table size";          // invalid size
    if (fxn != "XOR" && fxn != "Last7") return "Bad hash function"; // invalid hash
    if (collision != "Linear" && collision != "Double") return "Bad collision resolution strategy"; // invalid collision

    Keys.assign(table_size, ""); // initialize keys
    Vals.assign(table_size, ""); // initialize values

    Fxn = (fxn == "XOR") ? 'X' : 'L';  // choose hash function
    Coll = (collision == "Linear") ? 'L' : 'D'; // choose collision strategy

    return "";
}

// adds a key-value pair to the hash table
string Hash_202::Add(const string &key, const string &val){
    (void) key;
    (void) val;

    istringstream ss;
    int hexInt = 0, xorHash = 0, origIndex = 0, origHex = 0, newIndex = 0, result = 0;
    size_t loopRepeat = 0, counter = 0;
    int currProbes = 0;
    string sevenDigits;

    if (Keys.empty()) return "Hash table not set up"; // check table exists
    if (key.empty()) return "Empty key";             // key can't be empty
    for (char c : key)
        if (c < '0' || (c > '9' && c < 'a') || c > 'f')
            return "Bad key (not all hex digits)";   // validate hex key
    if (val.empty()) return "Empty val";             // value can't be empty
    if (Nkeys == Keys.size()) return "Hash table full"; // table full

    if (Fxn == 'L') { // last7 hash
        if (key.size() < 7) { ss.str(key); ss >> hex >> hexInt; }
        else { sevenDigits = key.substr(key.size() - 7); ss.str(sevenDigits); ss >> hex >> hexInt; }
    } else { // xor hash
        for (unsigned int k = 0; k < key.size(); k++) {
            if (k % 7 == 0 && k != 0) {
                sevenDigits = key.substr(k - 7, 7);
                ss.clear(); ss.str(sevenDigits); ss >> hex >> hexInt;
                xorHash ^= hexInt; counter++;
            }
        }
        if ((counter * 7) < key.size()) {
            sevenDigits = key.substr(counter * 7);
            ss.clear(); ss.str(sevenDigits); ss >> hex >> hexInt;
            xorHash ^= hexInt;
        }
        hexInt = xorHash; counter = 0;
    }

    origHex = hexInt;
    origIndex = hexInt % Keys.size(); // compute first index

    if (Keys[origIndex] == "") { // empty slot
        Keys[origIndex] = key;
        Vals[origIndex] = val;
        Nkeys++;
    } else {
        if (Coll == 'L') { // linear probing
            for (size_t m = 0; m < Keys.size(); m++) {
                counter = (hexInt + m) % Keys.size();
                if (Keys[counter] == "") {
                    Keys[counter] = key;
                    Vals[counter] = val;
                    Nkeys++;
                    return "";
                } else if (Keys[counter] == key) {
                    Nprobes -= currProbes;
                    return "Key already in the table";
                }
                Nprobes++;
                currProbes++;
            }
            Nprobes -= currProbes;
            return "Hash table full";
        } else { // double hashing
            if (Fxn == 'L') { // second hash = xor
                xorHash = 0;
                for (unsigned n = 0; n < key.size(); n++) {
                    if (n % 7 == 0 && n != 0) {
                        sevenDigits = key.substr(n - 7, 7);
                        ss.clear(); ss.str(sevenDigits); ss >> hex >> hexInt;
                        xorHash ^= hexInt; counter++;
                    }
                }
                if ((counter * 7) < key.size()) {
                    sevenDigits = key.substr(counter * 7);
                    ss.clear(); ss.str(sevenDigits); ss >> hex >> hexInt;
                    xorHash ^= hexInt;
                }
                hexInt = xorHash;
            } else { // second hash = last7
                if (key.size() < 7) { ss.clear(); ss.str(key); ss >> hex >> hexInt; }
                else { sevenDigits = key.substr(key.size() - 7); ss.clear(); ss.str(sevenDigits); ss >> hex >> hexInt; }
            }

            newIndex = hexInt % Keys.size();
            if (newIndex == 0) newIndex = 1;

            for (loopRepeat = 0; loopRepeat < Keys.size(); loopRepeat++) { // double hash probe
                result = (origHex + (newIndex * loopRepeat)) % Keys.size();
                if (Keys[result] == "") {
                    Keys[result] = key;
                    Vals[result] = val;
                    Nkeys++;
                    return "";
                } else if (Keys[result] == key) {
                    Nprobes -= currProbes;
                    return "Key already in the table";
                }
                Nprobes++;
                currProbes++;
            }
            Nprobes -= currProbes;
            return (Nkeys < Keys.size()) ? "Cannot insert key" : "Hash table full";
        }
    }
    return "";
}

// looks up a key and returns the associated value
string Hash_202::Find(const string &key){
    if (Keys.empty()) return ""; // table not ready
    for (char c : key)
        if (c < '0' || (c > '9' && c < 'a') || c > 'f') return ""; // invalid key

    for (unsigned int j = 0; j < Keys.size(); j++) {
        if (key == Keys[j]) return Vals[j]; // found
    }
    return "";
}

// prints all non-empty entries in the hash table
void Hash_202::Print() const {
    if (!Keys.empty()) {
        for (unsigned int i = 0; i < Keys.size(); i++) {
            if (!Keys[i].empty()) printf("%5d %s %s\n", i, Keys[i].c_str(), Vals[i].c_str()); // print slot
        }
    }
}

// returns total number of probes performed so far
size_t Hash_202::Total_Probes(){
    int total = 0;
    if (!Keys.empty()) {
        for (unsigned int i = 0; i < Keys.size(); i++) {
            if (!Keys[i].empty()) total = Nprobes; // count probes
        }
    }
    return total;
}

