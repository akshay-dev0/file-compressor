#include <iostream>
#include <stdio.h>
#include "commonTypes.h"

#define     NEXT_LINE               std::cout << std::endl;
#define     DUMYY_ARRAY_LENGTH      10

void heapSort(freqtable_t *&arg_FreqArr, int arg_Count);
void heapify(freqtable_t *&arg_FreqArr, int arg_Count, int i);
void swap(freqtable_t *arg_FreqArr_1, freqtable_t *arg_FreqArr_2);
