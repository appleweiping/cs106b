/*
 * Huffman.h — declarations for Assignment 6: Huffman Coding.
 */
#ifndef _huffman_h
#define _huffman_h

#include <string>
#include "EncodingTree.h"

/* Recursively frees an encoding tree. */
void deallocateTree(EncodingTreeNode* root);

/* Encodes `text` to a bitstream using the code implied by `tree`. */
Queue<Bit> encodeText(EncodingTreeNode* tree, const std::string& text);

/* Decodes a bitstream back to text using `tree`. Consumes messageBits. */
std::string decodeText(EncodingTreeNode* tree, Queue<Bit>& messageBits);

/* Serialises a tree into (shape, leaves) via a pre-order traversal. */
void flattenTree(EncodingTreeNode* tree, Queue<Bit>& treeShape, Queue<char>& treeLeaves);

/* Rebuilds a tree from its flattened (shape, leaves) form. Consumes both. */
EncodingTreeNode* unflattenTree(Queue<Bit>& treeShape, Queue<char>& treeLeaves);

/* Builds an optimal Huffman tree for `text`. Requires >= 2 distinct chars. */
EncodingTreeNode* buildHuffmanTree(const std::string& text);

/* Full pipeline: text -> optimal tree + encoded bits (flattened). */
EncodedData compress(const std::string& messageText);

/* Inverse of compress: reconstructs the original text. */
std::string decompress(EncodedData& data);

#endif // _huffman_h
