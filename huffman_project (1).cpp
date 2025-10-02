#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>
#include <string>

using namespace std;

struct HuffmanNode {
    char character;
    int frequency;
    HuffmanNode* left;
    HuffmanNode* right;

    HuffmanNode(char ch, int freq, HuffmanNode* l = nullptr, HuffmanNode* r = nullptr)
        : character(ch), frequency(freq), left(l), right(r) {}

    ~HuffmanNode() {
        delete left;
        delete right;
    }
};

struct Compare {
    bool operator()(HuffmanNode* a, HuffmanNode* b) {
        return a->frequency > b->frequency;
    }
};

HuffmanNode* buildHuffmanTree(const unordered_map<char, int>& freqMap) {
    priority_queue<HuffmanNode*, vector<HuffmanNode*>, Compare> minHeap;

    for (const auto& pair : freqMap) {
        minHeap.push(new HuffmanNode(pair.first, pair.second));
    }

    while (minHeap.size() > 1) {
        HuffmanNode* left = minHeap.top(); minHeap.pop();
        HuffmanNode* right = minHeap.top(); minHeap.pop();
        HuffmanNode* internalNode = new HuffmanNode('\0', left->frequency + right->frequency, left, right);
        minHeap.push(internalNode);
    }

    return minHeap.top();
}

void generateCodes(HuffmanNode* root, string code, unordered_map<char, string>& huffmanCodes) {
    if (!root) return;
    if (!root->left && !root->right) {
        huffmanCodes[root->character] = code;
    }
    generateCodes(root->left, code + "0", huffmanCodes);
    generateCodes(root->right, code + "1", huffmanCodes);
}

string encode(const string& text, const unordered_map<char, string>& huffmanCodes) {
    string encodedText = "";
    for (char c : text) {
        encodedText += huffmanCodes.at(c);
    }
    return encodedText;
}

string decode(const string& encodedText, HuffmanNode* root) {
    string decodedText = "";
    HuffmanNode* current = root;

    for (char bit : encodedText) {
        current = (bit == '0') ? current->left : current->right;
        if (!current->left && !current->right) {
            decodedText += current->character;
            current = root;
        }
    }

    return decodedText;
}

int main() {
    string text;
    cout << "Enter text to encode: ";
    getline(cin, text);

    unordered_map<char, int> freqMap;
    for (char c : text) {
        freqMap[c]++;
    }

    if (freqMap.empty()) {
        cout << "Error: No text entered. Exiting." << endl;
        return 1;
    }

    cout << "\nFrequency Table:\nCharacter | Frequency\n----------|-----------" << endl;
    for (const auto& pair : freqMap) {
        if (pair.first == ' ') cout << "  space   |     " << pair.second << endl;
        else if (pair.first == '\n') cout << "  newline |     " << pair.second << endl;
        else if (pair.first == '\t') cout << "    tab   |     " << pair.second << endl;
        else cout << "    " << pair.first << "     |     " << pair.second << endl;
    }

    HuffmanNode* root = buildHuffmanTree(freqMap);
    unordered_map<char, string> huffmanCodes;
    generateCodes(root, "", huffmanCodes);

    cout << "\nHuffman Codes:\nCharacter | Huffman Code\n----------|-------------" << endl;
    for (const auto& pair : huffmanCodes) {
        if (pair.first == ' ') cout << "  space   | " << pair.second << endl;
        else if (pair.first == '\n') cout << "  newline | " << pair.second << endl;
        else if (pair.first == '\t') cout << "    tab   | " << pair.second << endl;
        else cout << "    " << pair.first << "     | " << pair.second << endl;
    }

    string encodedText = encode(text, huffmanCodes);
    cout << "\nEncoded text: " << encodedText << endl;

    string decodedText = decode(encodedText, root);
    cout << "Decoded text: " << decodedText << endl;

    cout << "\nOriginal size (ASCII): " << text.length() * 8 << " bits" << endl;
    cout << "Compressed size: " << encodedText.length() << " bits" << endl;
    double ratio = (double)(text.length() * 8) / encodedText.length();
    cout << "Compression ratio: " << ratio << endl;

    delete root;
    return 0;
}
