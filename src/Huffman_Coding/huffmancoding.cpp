#include <sstream> // Include for std::istringstream
#include <iostream>
#include <queue>
#include <fstream>
#include <unordered_map>

#include "huffmancoding.h"
#include "huffmannode.h"
#include "readwritebin.h"

// Function to compare two nodes (used for priority queue)
struct Compare 
{
    bool operator()(HuffmanNode* left, HuffmanNode* right)
    {
        return left->frequency > right->frequency; // Min-heap based on frequency
    }
};

// Function to build the Huffman tree
HuffmanNode* buildHuffmanTree(freqtable_t* freqTable, int size) 
{
    priority_queue<HuffmanNode*, vector<HuffmanNode*>, Compare> minHeap;

    // Create a leaf node for each character in the frequency table and add it to the priority queue
    for (int i = 0; i < size; ++i) 
    {
        if (freqTable[i].letterCount > 0) // Only add characters with non-zero frequency
            minHeap.push(new HuffmanNode(freqTable[i].letter, freqTable[i].letterCount));
    }

    // Iterate until there is more than one node in the queue
    while (minHeap.size() > 1) 
    {
        // Extract the two nodes of lowest frequency
        HuffmanNode* left = minHeap.top();
        minHeap.pop();
        HuffmanNode* right = minHeap.top();
        minHeap.pop();

        // Create a new internal node with these two nodes as children
        HuffmanNode* internalNode = new HuffmanNode('\0', left->frequency + right->frequency);
        internalNode->left = left;
        internalNode->right = right;

        // Add the new internal node to the priority queue
        minHeap.push(internalNode);
    }

    // The remaining node is the root of the Huffman tree
    return minHeap.top();

}

// Function to generate the Huffman codes
void generateHuffmanCodes(HuffmanNode* root, const string& code, std::unordered_map<char, std::string>& huffmanCodes) 
{
    if (!root) return;

    // If this is a leaf node, store the character and its code
    if (root->left == nullptr && root->right == nullptr) 
    {
        huffmanCodes[root->character] = code;
    }

    // Traverse the left and right children
    generateHuffmanCodes(root->left, code + "0", huffmanCodes);
    generateHuffmanCodes(root->right, code + "1", huffmanCodes);
}

// Function to encode the input string using the Huffman codes
string huffmanEncode(HuffmanNode *&arg_root, const string& input, freqtable_t* freqTable, int size) 
{
    arg_root = buildHuffmanTree(freqTable, size);
    unordered_map<char, string> huffmanCodes;
    generateHuffmanCodes(arg_root, "", huffmanCodes); // Generate codes based on the Huffman tree

    string encodedString;
    for (char ch : input)
        encodedString += huffmanCodes[ch];

    //cout << "[DEBUG]: " << "huffmanEncode(): " << "encodedString len: " << encodedString.length() << endl ;
    //cout << "[DEBUG]: " << "huffmanEncode(): " << "encodedString: " << encodedString << endl ;

    return encodedString;
}

// Function to serialize the Huffman tree
void serializeTree(HuffmanNode* root, string& serializedTree) 
{
    if (!root) 
    {
        serializedTree += '#'; // Use a special character to denote null
        return;
    }
    serializedTree += root->character; // Store the character
    serializeTree(root->left, serializedTree); // Serialize left subtree
    serializeTree(root->right, serializedTree); // Serialize right subtree
}

// Function to deserialize the Huffman tree
HuffmanNode* deserializeTree(const string& serializedTree, size_t& index) 
{
    // Check if the index is out of bounds
    if (index >= serializedTree.size()) {
        return nullptr; // End of string reached
    }

    char ch = serializedTree[index++];
    
    // Check for null character
    if (ch == '#') {
        return nullptr; // Null character indicates no node
    }
    // Create a new node with the character read
    HuffmanNode* node = new HuffmanNode(ch, 0); // Assuming the second parameter is frequency, set it to 0 for now
    node->left = deserializeTree(serializedTree, index); // Deserialize left subtree
    node->right = deserializeTree(serializedTree, index); // Deserialize right subtree
    return node;
}


// Function to free the Huffman tree
void freeHuffmanTree(HuffmanNode* root) 
{
    if (root) 
    {
        freeHuffmanTree(root->left);
        freeHuffmanTree(root->right);
        delete root;
    }
}

// Function to decode the encoded string using the Huffman tree
string huffmanDecode(HuffmanNode* root, const string& encodedString) 
{
    string decodedString;
    HuffmanNode* currentNode = root;
    for (char bit : encodedString) 
    {
        currentNode = (bit == '0') ? currentNode->left : currentNode->right;
        
        if (!currentNode->left && !currentNode->right) // Leaf node 
        {
            decodedString += currentNode->character;
            currentNode = root; // Reset to root for the next character
        }
    }
    cout << "[DEBUG]: " << "huffmanDecode()" << endl;
    return decodedString;
}