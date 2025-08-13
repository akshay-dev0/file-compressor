#include "heapsort.h"

// Main function to implement heap sort
void heapSort(freqtable_t *&arg_FreqArr, int arg_Count)
{
    // Build heap (rearrange array)
    for (int i = arg_Count / 2 - 1; i >= 0; i--)
    heapify(arg_FreqArr, arg_Count, i);

    // One by one extract an element from heap
    for (int i = arg_Count - 1; i >= 0; i--) 
    {
        swap(&arg_FreqArr[0], &arg_FreqArr[i]);
        heapify(arg_FreqArr, i, 0); // call max heapify on the reduced heap
    }
}

// Function to heapify a subtree rooted with node i which is an index in arr[]
void heapify(freqtable_t *&arg_FreqArr, int arg_Count, int i)
{
    int largest = i; // Initialize largest as root
    int left = 2 * i + 1; // left = 2i + 1
    int right = 2 * i + 2; // right = 2*i + 2

    // If left child is larger than root
    if (left < arg_Count &&  arg_FreqArr[left].letterCount > arg_FreqArr[largest].letterCount)
        largest = left;

    // If right child is larger than largest so far
    if (right < arg_Count && arg_FreqArr[right].letterCount > arg_FreqArr[largest].letterCount)
        largest = right;

    // If largest is not root
    if (largest != i) 
    {
        swap(&arg_FreqArr[i], &arg_FreqArr[largest]); // Swap root with largest   
        heapify(arg_FreqArr, arg_Count, largest); // Recursively heapify the affected subtree
    }
}

// Function to swap two elements
void swap(freqtable_t *arg_FreqArr_1, freqtable_t *arg_FreqArr_2)
{
    freqtable_t temp = *arg_FreqArr_1;
    *arg_FreqArr_1 = *arg_FreqArr_2;
    *arg_FreqArr_2 = temp;
}