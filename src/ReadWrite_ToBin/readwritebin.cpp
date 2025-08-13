#include "readwritebin.h"
#include <iostream>
#include <fstream>
#include <sstream> 
#include <bitset>

// Function to write the encoded string and serialized Huffman tree to a binary file
void writeEncodedToFile(const string& encodedString, const string& serializedTree, const string& filename) 
{
    ofstream outFile(filename, ios::binary);
    if (!outFile) 
    {
        cerr << "Error opening file for writing: " << filename << endl;
        return;
    }

    // Get the original length of the encoded string
    size_t originalLength = encodedString.length();

    // Pad the encoded string to make its length a multiple of 8
    string paddedString = encodedString;
    while (paddedString.length() % 8 != 0) 
    {
        paddedString += '0'; // Pad with '0's
    }
    //cout << "[DEBUG]: " << "writeEncode(): " << "paddedString len: " << paddedString.length() << endl ;
    //cout << "[DEBUG]: " << "writeEncode(): " << "paddedString: " << paddedString << endl ;

    // Write the length of the serialized tree
    size_t serializedTreeLength = serializedTree.size();
    outFile.write(reinterpret_cast<const char*>(&serializedTreeLength), sizeof(serializedTreeLength));

    // Write the serialized Huffman tree
    outFile.write(serializedTree.c_str(), serializedTree.size());

    // Write the original length as a 4-byte integer
    outFile.write(reinterpret_cast<const char*>(&originalLength), sizeof(originalLength));

    // Convert the padded string to bytes
    string byteString;
    for (size_t i = 0; i < paddedString.length(); i += 8) 
    {
        string byte = paddedString.substr(i, 8); // Get 8 bits
        char byteValue = static_cast<char>(std::stoi(byte, nullptr, 2)); // Convert to char
        byteString.push_back(byteValue);
    }

    // Write the bytes to the file (encoded string)
    outFile.write(byteString.c_str(), byteString.size());

    outFile.close(); // Close the file
    //cout << "Encoded string and serialized tree written to " << filename << endl;
}


// Function to read the serialized Huffman tree and encoded string from a binary file
void readEncodedFromFile(const string& filename, string& encodedString, string& serializedTree)
{
    ifstream inFile(filename, ios::binary);
    if (!inFile) 
    {
        cerr << "Error opening file for reading: " << filename << endl;
        return;
    }
    
    // Read the length of the serialized tree
    size_t serializedTreeLength;
    inFile.read(reinterpret_cast<char*>(&serializedTreeLength), sizeof(serializedTreeLength));

    // Read the serialized Huffman tree
    serializedTree.resize(serializedTreeLength);
    inFile.read(&serializedTree[0], serializedTreeLength);
    
    // Read the original length of the encoded string
    size_t originalLength;
    inFile.read(reinterpret_cast<char*>(&originalLength), sizeof(originalLength));

    // Read the encoded string bytes
    string byteString;
    char byte;

    // Read the encoded string bytes
    while (inFile.read(&byte, sizeof(byte)))
    {
        // Convert byte to binary string
        bitset<8> bits(byte);
        byteString += bits.to_string(); // Append the binary representation
    }

    // Trim the encoded string to the original length
    encodedString = byteString.substr(0, originalLength);

    inFile.close(); // Close the file
    //cout << "[DEBUG]: readEncodedFromFile(): " << filename << ": (Read)" << endl;
}