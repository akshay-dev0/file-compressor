// HuffmanNode.h
#ifndef HUFFMANNODE_H
#define HUFFMANNODE_H

struct HuffmanNode 
{
    char character;
    int frequency;
    HuffmanNode* left;
    HuffmanNode* right;

    HuffmanNode(char ch, int freq) : character(ch), frequency(freq), left(nullptr), right(nullptr) {}
};

#endif // HUFFMANNODE_H
