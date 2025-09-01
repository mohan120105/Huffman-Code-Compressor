# Huffman Coding File Compressor

A **command-line tool** developed in **C++** for efficient, **lossless file compression and decompression** using the Huffman Coding algorithm. This project highlights the practical use of **fundamental data structures** and **greedy algorithms** in real-world applications.

---

## 🚀 Features

* **Lossless Compression** – Original files can be perfectly reconstructed.
* **Decompression Support** – Restore files back to their original state.
* **Command-Line Interface (CLI)** – Simple and intuitive for easy operation.
* **Performance Metrics** – Displays original size, compressed size, and compression ratio.
* **Binary File Handling** – Efficient bit-level operations for compact storage.

---

## ⚙️ How It Works

The tool applies **Huffman Coding**, a greedy algorithm that assigns variable-length binary codes to characters based on their frequencies.

1. **Frequency Analysis** – Count character occurrences in the input file.
2. **Build Huffman Tree** – Construct a binary tree using a **min-priority queue**.
3. **Generate Codes** – Traverse the tree to create variable-length codes (`0` = left, `1` = right).

   * Frequent characters → shorter codes
   * Rare characters → longer codes
4. **Encode & Store** –

   * Write a header (frequency map) for reconstruction.
   * Encode content using Huffman codes.
   * Pack bits into bytes for maximum efficiency.
5. **Decode** –

   * Rebuild the Huffman tree from the header.
   * Read encoded data bit-by-bit and map back to original characters.

---

## 🛠️ Getting Started

### Prerequisites

* **C++17 or later**
* Compiler such as **g++** (comes with MinGW or TDM-GCC in Dev-C++).

### 🔧 Compilation

Open a terminal/command prompt in the project directory and run:

```bash
# Compile compressor
g++ compressor.cpp -o compress.exe -std=c++17

# Compile decompressor
g++ decompressor.cpp -o decompress.exe -std=c++17
```

### ▶️ Usage

#### Compress a file

```bash
./compress.exe <input-file-path> <output-file-path.huf>
```

Example:

```bash
./compress.exe my_document.txt compressed_doc.huf
```

#### Decompress a file

```bash
./decompress.exe <compressed-file.huf> <restored-file-path>
```

Example:

```bash
./decompress.exe compressed_doc.huf restored_document.txt
```

---

## 📚 Technologies & Concepts

**Language**: C++

**Core Algorithm**: Huffman Coding (Greedy Algorithm)

**Key Data Structures**:

* Min-Priority Queue (`std::priority_queue`)
* Hash Maps (`std::unordered_map`)
* Binary Trees

**Concepts Demonstrated**:

* File I/O (binary & text handling)
* Bit manipulation
* Command-line argument parsing
* Dynamic memory management

---

## 📊 Example Output

```
Original Size:  120 KB
Compressed Size:  45 KB
Compression Ratio: 62.5%
```
