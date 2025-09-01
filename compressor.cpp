#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <queue>
#include <unordered_map>
#include <iomanip> // Required for std::setprecision

// Structure for a node in the Huffman Tree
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

// Comparator for the min-priority queue
struct Compare {
    bool operator()(Node* l, Node* r) {
        return l->freq > r->freq;
    }
};

// Recursive function to generate Huffman codes by traversing the tree
void generateCodes(Node* root, const std::string& str, std::unordered_map<unsigned char, std::string>& huffmanCode) {
    if (!root) {
        return;
    }

    // If it's a leaf node, it contains a character
    if (!root->left && !root->right) {
        huffmanCode[root->data] = str;
    }

    generateCodes(root->left, str + "0", huffmanCode);
    generateCodes(root->right, str + "1", huffmanCode);
}

// Main function to compress a file
void compressFile(const std::string& inputFilePath, const std::string& outputFilePath) {
    // 1. Read the input file and count character frequencies
    std::unordered_map<unsigned char, int> freqMap;
    std::ifstream inputFile(inputFilePath, std::ios::binary);
    if (!inputFile.is_open()) {
        std::cerr << "Error: Could not open input file." << std::endl;
        return;
    }

    // **FIX:** Use `unsigned char` to correctly handle all 256 possible byte values.
    unsigned char c;
    while (inputFile.get(reinterpret_cast<char&>(c))) {
        freqMap[c]++;
    }
    inputFile.close();

    if (freqMap.empty()) {
        std::cout << "Input file is empty. Nothing to compress." << std::endl;
        std::ofstream outputFile(outputFilePath, std::ios::binary);
        outputFile.close();
        return;
    }
    
    // 2. Build the Huffman Tree
    std::priority_queue<Node*, std::vector<Node*>, Compare> minHeap;
    for (auto pair : freqMap) {
        minHeap.push(new Node(pair.first, pair.second));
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
    Node* root = minHeap.top();

    // 3. Generate Huffman codes
    std::unordered_map<unsigned char, std::string> huffmanCode;
    generateCodes(root, "", huffmanCode);

    // 4. Write the compressed file
    std::ofstream outputFile(outputFilePath, std::ios::binary);
    if (!outputFile.is_open()) {
        std::cerr << "Error: Could not open output file for writing." << std::endl;
        delete root;
        return;
    }

    // --- Write Header ---
    size_t mapSize = freqMap.size();
    outputFile.write(reinterpret_cast<const char*>(&mapSize), sizeof(mapSize));

    for (const auto& pair : freqMap) {
        outputFile.write(reinterpret_cast<const char*>(&pair.first), sizeof(pair.first));
        outputFile.write(reinterpret_cast<const char*>(&pair.second), sizeof(pair.second));
    }

    // --- Write Encoded Data ---
    inputFile.open(inputFilePath, std::ios::binary);
    
    unsigned char buffer = 0;
    int bits_in_buffer = 0;

    // **FIX:** Use `unsigned char` here as well for the second read-through.
    while (inputFile.get(reinterpret_cast<char&>(c))) {
        std::string code = huffmanCode[c];
        for (char bit : code) {
            buffer = (buffer << 1) | (bit - '0');
            bits_in_buffer++;

            if (bits_in_buffer == 8) {
                outputFile.write(reinterpret_cast<const char*>(&buffer), sizeof(buffer));
                buffer = 0;
                bits_in_buffer = 0;
            }
        }
    }

    if (bits_in_buffer > 0) {
        buffer <<= (8 - bits_in_buffer);
        outputFile.write(reinterpret_cast<const char*>(&buffer), sizeof(buffer));
    }

    inputFile.close();
    outputFile.close();
    delete root;

    // Calculate and display compression ratio
    std::ifstream originalFile(inputFilePath, std::ios::ate | std::ios::binary);
    std::ifstream compressedFile(outputFilePath, std::ios::ate | std::ios::binary);
    long long originalSize = originalFile.tellg();
    long long compressedSize = compressedFile.tellg();
    originalFile.close();
    compressedFile.close();
    
    double ratio = 0.0;
    if (originalSize > 0) {
       ratio = (1.0 - static_cast<double>(compressedSize) / originalSize) * 100.0;
    }

    std::cout << "File compressed successfully." << std::endl;
    std::cout << "Original size: " << originalSize << " bytes" << std::endl;
    std::cout << "Compressed size: " << compressedSize << " bytes" << std::endl;
    std::cout << "Compression ratio: " << std::fixed << std::setprecision(2) << ratio << "%" << std::endl;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <input_file> <output_file>" << std::endl;
        return 1;
    }

    std::string inputFilePath = argv[1];
    std::string outputFilePath = argv[2];

    compressFile(inputFilePath, outputFilePath);

    return 0;
}
