// HuffmanCoding.h
#ifndef HUFFMANCODING_H
#define HUFFMANCODING_H

#include <unordered_map>
#include <string>
#include <vector>
#include "huffmannode.h"
#include "commonTypes.h"

using namespace std;

HuffmanNode* buildHuffmanTree(freqtable_t* freqTable, int size);

void generateHuffmanCodes(HuffmanNode* root, const std::string& code, std::unordered_map<char, std::string>& huffmanCodes);

string huffmanEncode(HuffmanNode *&arg_root, const std::string& input, freqtable_t* freqTable, int size);

std::string huffmanDecode(HuffmanNode* root, const std::string& encodedString);

void serializeTree(HuffmanNode* root, string& serializedTree);

HuffmanNode* deserializeTree(const string& serializedTree, size_t& index);

void freeHuffmanTree(HuffmanNode* root);

#endif // HUFFMANCODING_H