#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <queue>
#include <unordered_map>

// The Node structure must be identical to the one in the compressor
struct Node {
    unsigned char data;
    int freq;
    Node *left, *right;

    Node(unsigned char data, int freq) : data(data), freq(freq), left(nullptr), right(nullptr) {}

    // Destructor to free memory recursively
    ~Node() {
        delete left;
        delete right;
    }
};

// The Comparator must also be identical
struct Compare {
    bool operator()(Node* l, Node* r) {
        return l->freq > r->freq;
    }
};

// Function to rebuild the Huffman tree from the frequency map
Node* buildHuffmanTree(const std::unordered_map<unsigned char, int>& freqMap) {
    std::priority_queue<Node*, std::vector<Node*>, Compare> minHeap;
    for (auto pair : freqMap) {
        minHeap.push(new Node(pair.first, pair.second));
    }

    if (minHeap.empty()) {
        return nullptr;
    }

    while (minHeap.size() > 1) {
        Node* left = minHeap.top();
        minHeap.pop();
        Node* right = minHeap.top();
        minHeap.pop();
        
        Node* internalNode = new Node('\0', left->freq + right->freq);
        internalNode->left = left;
        internalNode->right = right;
        minHeap.push(internalNode);
    }
    return minHeap.top();
}


// Main function to decompress a file
void decompressFile(const std::string& inputFilePath, const std::string& outputFilePath) {
    std::ifstream inputFile(inputFilePath, std::ios::binary);
    if (!inputFile.is_open()) {
        std::cerr << "Error: Could not open input file." << std::endl;
        return;
    }

    // 1. Read the Header and reconstruct the frequency map
    std::unordered_map<unsigned char, int> freqMap;
    size_t mapSize;
    inputFile.read(reinterpret_cast<char*>(&mapSize), sizeof(mapSize));

    if (inputFile.gcount() != sizeof(mapSize)) {
        if (inputFile.gcount() == 0) { // Check if the original file was empty
             std::ofstream outputFile(outputFilePath, std::ios::binary);
             outputFile.close();
             std::cout << "File decompressed successfully (original was empty)." << std::endl;
             return;
        }
        std::cerr << "Error: Invalid or corrupted header." << std::endl;
        return;
    }

    long long totalChars = 0;
    for (size_t i = 0; i < mapSize; ++i) {
        unsigned char character;
        int frequency;
        inputFile.read(reinterpret_cast<char*>(&character), sizeof(character));
        inputFile.read(reinterpret_cast<char*>(&frequency), sizeof(frequency));
        freqMap[character] = frequency;
        totalChars += frequency;
    }
    
    // 2. Rebuild the Huffman Tree
    Node* root = buildHuffmanTree(freqMap);
    if (!root) {
        std::cerr << "Error: Failed to rebuild Huffman tree." << std::endl;
        if(mapSize > 0) std::cerr << "The compressed file may be corrupted or empty." << std::endl;
        return;
    }
    
    // Handle case of single character file
    if (!root->left && !root->right) {
        std::ofstream outputFile(outputFilePath, std::ios::binary);
        for(int i = 0; i < root->freq; ++i) {
            outputFile.put(root->data);
        }
        outputFile.close();
        delete root;
        std::cout << "File decompressed successfully." << std::endl;
        return;
    }

    // 3. Decode the data
    std::ofstream outputFile(outputFilePath, std::ios::binary);
    Node* currentNode = root;
    long long charsWritten = 0;

    // **FIX:** Use `unsigned char` to correctly read byte values from 0-255.
    unsigned char byte;
    while (inputFile.get(reinterpret_cast<char&>(byte)) && charsWritten < totalChars) {
        for (int i = 7; i >= 0; --i) {
            if (charsWritten == totalChars) break;

            // Get the bit at position i
            bool bit = (byte >> i) & 1;

            if (bit) { // '1' means go right
                currentNode = currentNode->right;
            } else {   // '0' means go left
                currentNode = currentNode->left;
            }

            // If it's a leaf node, we found a character
            if (currentNode && !currentNode->left && !currentNode->right) {
                outputFile.put(currentNode->data);
                charsWritten++;
                currentNode = root; // Go back to the root for the next character
            }
        }
    }

    // Clean up
    inputFile.close();
    outputFile.close();
    delete root;

    std::cout << "File decompressed successfully." << std::endl;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <input_file.huf> <output_file>" << std::endl;
        return 1;
    }

    std::string inputFilePath = argv[1];
    std::string outputFilePath = argv[2];

    decompressFile(inputFilePath, outputFilePath);

    return 0;
}
