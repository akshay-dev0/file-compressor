// writetobin.h
#ifndef WRITETOBIN_H
#define WRITETOBIN_H

#include <fstream>
#include <string>
#include <iostream>
#include <bitset>

using namespace std;

void writeEncodedToFile(const string& encodedString, const string& serializedTree, const string& filename);

void readEncodedFromFile(const string& filename, string& encodedString, string& serializedTree);

#endif // WRITETOBIN_H