#ifndef FREQTABLE_H
#define FREQTABLE_H

#include <iostream>
#include <string.h>
#include <stdlib.h>
#include "commonTypes.h"

// Macros
#define ASCII_START_OFFSET      0
#define ASCII_END_OFFSET        127 
#define ARR_LETTERS_MAX_LEN     ASCII_END_OFFSET

using namespace std;

// User Defined Data Types

// Function prototypes
void allocateString(char *&arg_string, const char *arg_rt_string);
int storeCountOccurance_TempBuf(int *arg_LetterArr, const char *arg_String);
void storeFrquency(freqtable_t *&arg_FreqTable, const int* arg_LetterArr, const int arg_Count);
void display_LetterArray(const int *);
void display_FreqArray(const freqtable_t *, const int);

#endif // FREQTABLE_H