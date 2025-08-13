#include <iostream>
#include <stdio.h>
#include <strings.h>
#include <fstream>
#include <sstream>

#include "huffmannode.h"
#include "huffmancoding.h"
#include "readwritebin.h"
#include "commonDefines.h"

using namespace std;

void decodeFile(const string& t_input_FileName, const string& outputFilename);

int main(int argc, char *argv[])
{
    if(argc != 3)
    {
        cerr << "Usage: " << argv[0] << " <file_name.huf> " << "<file_name.txt>" << endl;
        return 1;
    }

    const string t_input_FileName = argv[1];
    const string t_output_FileName = argv[2];

    decodeFile(t_input_FileName, t_output_FileName);


    return 0;
}

/* Function definition */
void decodeFile(const string& t_input_FileName, const string& outputFilename)
{
    string encodedString;
    string serializedTree;

    // Read the encoded string and serialized tree from the file
    readEncodedFromFile(t_input_FileName, encodedString, serializedTree);

    // Deserialize the Huffman tree
    size_t index = 0;
    HuffmanNode* root = deserializeTree(serializedTree, index);
    if (root == nullptr) 
    {
        cerr << "Failed to deserialize Huffman tree." << endl;
        return;
    }
    
    // Decode the encoded string
    string decodedString = huffmanDecode(root, encodedString);

    // Write the decoded string to the output file
    ofstream outFile(outputFilename);
    if (!outFile) 
    {
        cerr << "Error opening file for writing: " << outputFilename << endl;
        return;
    }
    outFile << decodedString;

    outFile.close();

    // Free the Huffman tree
    freeHuffmanTree(root); // Implement this function to free the tree
    cout << "Decoded string written to " << outputFilename << endl;
}