/*
 * Huffman.cpp — Assignment 6: Huffman Coding.
 * -------------------------------------------
 * A complete compress/decompress pipeline built on a Huffman coding tree.
 *
 *   compress(text) = flattenTree(buildHuffmanTree(text)) + encodeText(...)
 *   decompress(data) = decodeText(unflattenTree(shape, leaves), messageBits)
 *
 * The five workhorse functions are:
 *   - buildHuffmanTree : frequency-count the text, then repeatedly merge the
 *                        two lowest-frequency subtrees (via a priority queue)
 *                        into optimal prefix-free codes.
 *   - encodeText       : walk the tree once to build char -> bit-path codes,
 *                        then translate the message.
 *   - decodeText       : follow bits from the root; emit a char at each leaf.
 *   - flattenTree      : pre-order serialise (1 = interior, 0 = leaf) + leaves.
 *   - unflattenTree    : rebuild the exact tree from that serialisation.
 */
#include "Huffman.h"
#include "map.h"
#include "priorityqueue.h"
#include "error.h"
using namespace std;

void deallocateTree(EncodingTreeNode* root) {
    if (root == nullptr) return;
    deallocateTree(root->zero);
    deallocateTree(root->one);
    delete root;
}

/* --- encodeText --- */

/* Depth-first walk that records the 0/1 path to every leaf. */
static void buildCodes(EncodingTreeNode* node, const string& path,
                       Map<char, string>& codes) {
    if (isLeaf(node)) {
        // A one-leaf tree would give an empty code; buildHuffmanTree forbids it,
        // but guard anyway so a lone leaf still gets a usable "0".
        codes[node->ch] = path.empty() ? "0" : path;
        return;
    }
    buildCodes(node->zero, path + "0", codes);
    buildCodes(node->one,  path + "1", codes);
}

Queue<Bit> encodeText(EncodingTreeNode* tree, const string& text) {
    Map<char, string> codes;
    buildCodes(tree, "", codes);

    Queue<Bit> bits;
    for (char c : text) {
        const string& code = codes[c];
        for (char bit : code) bits.enqueue(bit == '1' ? ONE : ZERO);
    }
    return bits;
}

/* --- decodeText --- */

string decodeText(EncodingTreeNode* tree, Queue<Bit>& messageBits) {
    string result;
    EncodingTreeNode* node = tree;
    while (!messageBits.isEmpty()) {
        Bit b = messageBits.dequeue();
        node = (b == ZERO) ? node->zero : node->one;
        if (isLeaf(node)) {       // reached a character
            result += node->ch;
            node = tree;          // restart from the root
        }
    }
    return result;
}

/* --- flattenTree / unflattenTree --- */

void flattenTree(EncodingTreeNode* tree, Queue<Bit>& treeShape,
                 Queue<char>& treeLeaves) {
    if (isLeaf(tree)) {
        treeShape.enqueue(ZERO);
        treeLeaves.enqueue(tree->ch);
    } else {
        treeShape.enqueue(ONE);
        flattenTree(tree->zero, treeShape, treeLeaves);
        flattenTree(tree->one,  treeShape, treeLeaves);
    }
}

EncodingTreeNode* unflattenTree(Queue<Bit>& treeShape, Queue<char>& treeLeaves) {
    Bit b = treeShape.dequeue();
    if (b == ZERO) {                       // leaf
        return new EncodingTreeNode(treeLeaves.dequeue());
    }
    EncodingTreeNode* zero = unflattenTree(treeShape, treeLeaves);  // pre-order:
    EncodingTreeNode* one  = unflattenTree(treeShape, treeLeaves);  // left then right
    return new EncodingTreeNode(zero, one);
}

/* --- buildHuffmanTree --- */

EncodingTreeNode* buildHuffmanTree(const string& text) {
    // Frequency table.
    Map<char, int> freq;
    for (char c : text) freq[c]++;
    if (freq.size() < 2) {
        error("buildHuffmanTree: need at least two distinct characters");
    }

    // Seed a priority queue with one leaf per distinct character.
    PriorityQueue<EncodingTreeNode*> pq;
    for (char c : freq) pq.enqueue(new EncodingTreeNode(c), freq[c]);

    // Repeatedly merge the two lowest-frequency subtrees.
    while (pq.size() > 1) {
        double p0 = pq.peekPriority(); EncodingTreeNode* a = pq.dequeue();
        double p1 = pq.peekPriority(); EncodingTreeNode* b = pq.dequeue();
        EncodingTreeNode* merged = new EncodingTreeNode(a, b);
        pq.enqueue(merged, p0 + p1);
    }
    return pq.dequeue();
}

/* --- compress / decompress --- */

EncodedData compress(const string& messageText) {
    EncodingTreeNode* tree = buildHuffmanTree(messageText);

    EncodedData data;
    flattenTree(tree, data.treeShape, data.treeLeaves);
    data.messageBits = encodeText(tree, messageText);

    deallocateTree(tree);
    return data;
}

string decompress(EncodedData& data) {
    EncodingTreeNode* tree = unflattenTree(data.treeShape, data.treeLeaves);
    string text = decodeText(tree, data.messageBits);
    deallocateTree(tree);
    return text;
}
