/*
 * HuffmanTests.cpp — tests for Assignment 6: Huffman Coding.
 */
#include "Huffman.h"
#include "SimpleTest.h"
#include "map.h"
using namespace std;

/* Builds the small example tree used throughout the CS106B handout:
 *
 *          *
 *        /   \
 *       *     R      (R via 1)
 *      / \
 *     *   S          (S via 01)
 *    / \
 *   N   O            (N via 000, O via 001)
 */
static EncodingTreeNode* exampleTree() {
    EncodingTreeNode* NO = new EncodingTreeNode(new EncodingTreeNode('N'),
                                                new EncodingTreeNode('O'));
    EncodingTreeNode* NOS = new EncodingTreeNode(NO, new EncodingTreeNode('S'));
    return new EncodingTreeNode(NOS, new EncodingTreeNode('R'));
}

/* Counts the leaves in a tree (for structural checks). */
static int countLeaves(EncodingTreeNode* t) {
    if (t == nullptr) return 0;
    if (isLeaf(t)) return 1;
    return countLeaves(t->zero) + countLeaves(t->one);
}

PROVIDED_TEST("encodeText follows the tree paths") {
    EncodingTreeNode* tree = exampleTree();
    // N=000, O=001, R=1, S=01. "NOSR" -> 000 001 01 1
    Queue<Bit> bits = encodeText(tree, "NOSR");
    Queue<Bit> expected = { ZERO,ZERO,ZERO, ZERO,ZERO,ONE, ZERO,ONE, ONE };
    EXPECT_EQUAL(bits, expected);
    deallocateTree(tree);
}

PROVIDED_TEST("decodeText inverts encodeText") {
    EncodingTreeNode* tree = exampleTree();
    Queue<Bit> bits = encodeText(tree, "SONORONS");
    EXPECT_EQUAL(decodeText(tree, bits), "SONORONS");
    deallocateTree(tree);
}

PROVIDED_TEST("flattenTree then unflattenTree reproduces the tree") {
    EncodingTreeNode* tree = exampleTree();
    Queue<Bit> shape; Queue<char> leaves;
    flattenTree(tree, shape, leaves);
    // Pre-order shape: 1 1 1 0 0 0 0  (three interior, four leaves)
    EXPECT_EQUAL(shape, Queue<Bit>({ ONE, ONE, ONE, ZERO, ZERO, ZERO, ZERO }));
    EXPECT_EQUAL(leaves, Queue<char>({ 'N', 'O', 'S', 'R' }));

    EncodingTreeNode* rebuilt = unflattenTree(shape, leaves);
    // The rebuilt tree must encode identically.
    EncodingTreeNode* original = exampleTree();
    EXPECT_EQUAL(encodeText(rebuilt, "NOSR"), encodeText(original, "NOSR"));
    deallocateTree(rebuilt);
    deallocateTree(original);
    deallocateTree(tree);
}

PROVIDED_TEST("buildHuffmanTree needs at least two distinct characters") {
    EXPECT_ERROR(buildHuffmanTree(""));
    EXPECT_ERROR(buildHuffmanTree("aaaa"));
    EncodingTreeNode* t = buildHuffmanTree("ab");
    EXPECT_EQUAL(countLeaves(t), 2);
    deallocateTree(t);
}

PROVIDED_TEST("buildHuffmanTree gives shorter codes to more frequent chars") {
    // 'a' is far more common than 'z', so a's code must be no longer than z's.
    string text = string(100, 'a') + string(10, 'b') + "z";
    EncodingTreeNode* tree = buildHuffmanTree(text);
    Map<char,int> len;
    // Encode each single char and measure its bit-length.
    for (char c : {'a','b','z'}) len[c] = encodeText(tree, string(1,c)).size();
    EXPECT(len['a'] <= len['b']);
    EXPECT(len['b'] <= len['z']);
    deallocateTree(tree);
}

PROVIDED_TEST("compress then decompress is the identity on real text") {
    string text = "the quick brown fox jumps over the lazy dog";
    EncodedData data = compress(text);
    EXPECT_EQUAL(decompress(data), text);
}

STUDENT_TEST("Round-trips a variety of messages") {
    Vector<string> messages = {
        "aabbbcccc",
        "Mississippi",
        "abracadabra",
        "CS106B Programming Abstractions!",
        "112233445566778899",
    };
    for (const string& m : messages) {
        EncodedData data = compress(m);
        EXPECT_EQUAL(decompress(data), m);
    }
}

STUDENT_TEST("Huffman actually compresses repetitive English text") {
    // A realistic paragraph; skewed letter frequencies mean Huffman should
    // beat the fixed 8-bits-per-char baseline comfortably.
    string text;
    for (int i = 0; i < 40; i++)
        text += "the rain in spain falls mainly on the plain. ";
    EncodedData data = compress(text);

    int originalBits  = (int)text.size() * 8;
    int compressedBits = data.messageBits.size();
    double ratio = (double)compressedBits / originalBits;
    cout << "    [compression] " << text.size() << " chars: "
         << originalBits << " bits -> " << compressedBits
         << " bits (" << (int)(ratio * 100) << "% of original)" << endl;

    EXPECT(compressedBits < originalBits);   // must be a real saving
    EXPECT(ratio < 0.6);                      // and a substantial one
    EXPECT_EQUAL(decompress(data), text);     // still lossless
}

STUDENT_TEST("Every distinct byte value round-trips through the tree logic") {
    // Two-symbol alphabet is the minimal Huffman case; make sure it works.
    EncodedData data = compress("0101010011");
    EXPECT_EQUAL(decompress(data), "0101010011");
}
