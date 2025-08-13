#include <iostream>
#include <stdio.h>
#include <strings.h>
#include <fstream>
#include <sstream>
#include <iomanip> 

#include "freqtable.h"
#include "heapsort.h"
#include "huffmannode.h" 
#include "huffmancoding.h" 
#include "readwritebin.h" 
#include "commonDefines.h"

using namespace std;

#define LETTERS_MAX_LEN     ARR_LETTERS_MAX_LEN

typedef struct
{
    int originalLen;
    int encodedLen;
    float reductionRate;
}fileInfo_t;

/* Function prototype */
void readFile(const string &filename);
size_t readFileLength(const string &filename);
void calculate_ReductionRate(fileInfo_t *arg_FileInfo);
void display_Info(const fileInfo_t arg_FileInfo);

char *g_StringBuf = NULL;
char *g_SampleString = NULL;

int g_LetterCount_Arr[LETTERS_MAX_LEN] = {0};

freqtable_t *g_freqTable_1 = NULL;
HuffmanNode* g_huffmanRoot = NULL; // Global variable for Huffman tree

int main(int argc, char *argv[])
{
    if(argc != 3)
    {
        cerr << "Usage: " << argv[0] << " <file_name.txt> " << "<file_name.huf>" << endl;
        return 1;
    }
    
    fileInfo_t fileInformation;

    int t_count = 0;

    string t_input_FileName = argv[1];
    string t_output_FileName = argv[2];
    readFile(t_input_FileName);

    /*----------------------- Frequency Table -------------------------------------*/
    // Allocate and copy the sample string
    allocateString(g_StringBuf, g_SampleString);

    // Count occurrences of each letter
    t_count = storeCountOccurance_TempBuf(g_LetterCount_Arr, g_StringBuf);

    if(t_count == 0) // Handling error if ASCII range out of found or blank file
        return 1;
    
    // Debug purpose
    /*
    cout << "[DEBUG]: Main: String: " << g_StringBuf;
    cout << "[DEBUG]: Main: t_count = " << t_count << endl;
    */
    
    // Store frequency data
    storeFrquency(g_freqTable_1, g_LetterCount_Arr, t_count);
    /*-----------------------------------------------------------------------------*/


    /*----------------------- Heaping ---------------------------------------------*/
    // Sort frequency table using heap sort
    heapSort(g_freqTable_1, t_count);
    /*-----------------------------------------------------------------------------*/


    /*------------------------ Huffman Coding -------------------------------------*/
    // 1. Encode the data
    HuffmanNode* root = NULL;
    string encodedString = huffmanEncode(root, g_StringBuf, g_freqTable_1, t_count);

    // 2. Serialize the Huffman tree
    string serializedTree;
    serializeTree(root, serializedTree);

    // 3. Write encoded data with serialization
    // Write the serialized tree and encoded string to a file
    writeEncodedToFile(encodedString, serializedTree, t_output_FileName);

    // Deserialize the Huffman tree
    size_t index = 0;
    string treeStream(serializedTree);
    root = deserializeTree(treeStream, index);
    if (root == nullptr) 
    {
        cerr << "[DEBUG]: main " << "Failed to deserialize Huffman tree" << endl;
        return 1;
    }
    // Free the Huffman tree after encoding    
    freeHuffmanTree(root);
    // Free allocated memory
    free(g_SampleString);
    free(g_StringBuf);
    free(g_freqTable_1);
    

    fileInformation.originalLen = readFileLength(t_input_FileName);
    fileInformation.encodedLen = readFileLength(t_output_FileName);

    calculate_ReductionRate(&fileInformation);
    display_Info(fileInformation);

    return 0;
}

/* Function definition */
void readFile(const string &filename) 
{
    ifstream file(filename);
    if (!file) 
    {
        cerr << "Error opening file: " << filename << endl;
        exit(1);
    }

    // Get the length of the file
    file.seekg(0, ios::end);
    size_t length = file.tellg();
    file.seekg(0, ios::beg);

    // Allocate memory for the string buffer
    g_SampleString = (char *)malloc(length + 1); // +1 for null terminator
    if (g_SampleString == NULL) 
    {
        cerr << "Memory allocation failed!" << endl;
        exit(1);
    }

    // Read the file contents into the string buffer
    file.read(g_SampleString, length);
    g_SampleString[length] = '\0'; // Null-terminate the string

    file.close();
}

size_t readFileLength(const string &filename)
{
    ifstream file(filename);
    if (!file) 
    {
        cerr << "Error opening file: " << filename << endl;
        exit(1);
    }

    // Get the length of the file
    file.seekg(0, ios::end);
    size_t length = file.tellg();
    file.seekg(0, ios::beg);

    file.close();

    return length;
}

void calculate_ReductionRate(fileInfo_t *arg_FileInfo)
{
    arg_FileInfo->reductionRate = static_cast<float>( (100 * ( (arg_FileInfo->originalLen) - (arg_FileInfo->encodedLen) ) ) / static_cast<float>(arg_FileInfo->originalLen) );
}

void display_Info(const fileInfo_t arg_FileInfo)
{
    cout << "--- Compression done ---" << endl;
    cout << "Original file lenght:    " << arg_FileInfo.originalLen << " Bytes" << endl;
    cout << "Compresses file lenght:  " << arg_FileInfo.encodedLen << " Bytes" << endl;
    cout << "Reduction rate:          " << fixed << setprecision(2) << arg_FileInfo.reductionRate << "%" << endl;
}