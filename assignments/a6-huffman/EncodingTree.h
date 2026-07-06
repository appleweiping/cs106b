/*
 * EncodingTree.h — the Huffman tree node and the flattened-file format.
 * ---------------------------------------------------------------------
 * An EncodingTreeNode is a node in a Huffman coding tree:
 *   - A LEAF stores a character in `ch`; both child pointers are nullptr.
 *   - An INTERIOR node ignores `ch`; both `zero` and `one` are non-null.
 * Every interior node has exactly two children (the Huffman trees we build
 * are always full binary trees), so "leaf" == "zero == nullptr".
 *
 * EncodedData is the on-disk representation of a compressed file: the shape of
 * the tree, the tree's leaves in order, and the encoded message bits.
 */
#ifndef _encoding_tree_h
#define _encoding_tree_h

#include "bits.h"
#include "queue.h"

struct EncodingTreeNode {
    char ch;                    // meaningful only at a leaf
    EncodingTreeNode* zero;     // subtree reached by a 0 bit
    EncodingTreeNode* one;      // subtree reached by a 1 bit

    EncodingTreeNode(char c)
        : ch(c), zero(nullptr), one(nullptr) {}                 // leaf
    EncodingTreeNode(EncodingTreeNode* z, EncodingTreeNode* o)
        : ch('\0'), zero(z), one(o) {}                          // interior
};

/* A node is a leaf iff it has no children. */
inline bool isLeaf(EncodingTreeNode* node) { return node->zero == nullptr; }

/*
 * The flattened form of a compressed message:
 *  - treeShape:   pre-order bits, 1 = interior node, 0 = leaf
 *  - treeLeaves:  the leaf characters, in the order they appear left-to-right
 *  - messageBits: the Huffman-encoded message
 */
struct EncodedData {
    Queue<Bit>  treeShape;
    Queue<char> treeLeaves;
    Queue<Bit>  messageBits;
};

#endif // _encoding_tree_h
