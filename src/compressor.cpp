#include "../include/compressor.h"
#include "fstream"
#include "iostream"
#include <queue>
#include <vector>

void HuffmanCompressor::compress(const std::string& input_file, const std::string& output_file) {
    std::ifstream infile(input_file, std::ios::binary);

    if (!infile.is_open()) {
        std::cerr << "Error: could not open file:" << input_file << std::endl;
        return;
    }

    std::unordered_map<char,int> frequencies;
    char ch;

    // get because >> would destory whitespace
    while (infile.get(ch)) {
        frequencies[ch]++;
    }

    infile.close();
 
    build_tree(frequencies);
    for (const auto& [c, code] : huffman_codes) {
        std::cout << "char:  " << c << ",  code: " << code << std::endl;
    }

    std::ofstream outfile(output_file, std::ios::binary);
    std::ifstream infile(input_file, std::ios::binary);

    if (!infile.is_open()) {
        std::cerr << "Error: could not open file: " << input_file << std::endl;
    }

    int bit_count = 0;
    unsigned char bucket = 0;

    // encode the input to the output using the codes
    while (infile.get(ch)) {
        std::string code = huffman_codes[ch];

        // put the code for the current character into chars for the output file
        for (char bit : code) {
            // check if the bucket is full
            if (bit_count == 8) {
                // the bucket is full, so write it to the output, and reset.
                outfile.put(bucket);
                bit_count = 0;
                bucket = 0;
            }
            bucket <<= 1;
            if (bit == '1') {
                bucket |= 1;
            }
            bit_count++;
        }
        
    }
    // handle the last incomplete bucket
    while (bit_count > 0) {
        bit_count++;
        bucket <<= 1;
        if (bit_count == 8) {
            // the bucket is full, so write it to the output, and reset.
            outfile.put(bucket);
            bit_count = 0;
            bucket = 0;
        }
    }



}

void HuffmanCompressor::build_tree(const std::unordered_map<char,int>& frequencies) {
    std::priority_queue<std::shared_ptr<Node>, std::vector<std::shared_ptr<Node>>, Compare> pq;

    // create leaves of the huffman tree
    for (const auto& [ch, f] : frequencies) {
        pq.push(std::make_shared<Node>(ch,f));
    }

    // create the huffman tree using the min heap
    while (pq.size() > 1) {
        auto left = pq.top();
        pq.pop();
        auto right = pq.top();
        pq.pop();

        auto parent = std::make_shared<Node>('\0', left->freq + right->freq);
        parent->left = left;
        parent->right = right;
        pq.push(parent);
    }

    if (!pq.empty()) {
        std::shared_ptr<Node> root = pq.top();
        generate_codes(root, "");
    }
}

void HuffmanCompressor::generate_codes(std::shared_ptr<Node> root, std::string code) {
    if (!root) return;
    char c = root->ch;
    if (c != '\0') {
        huffman_codes[c] = code;
    }

    generate_codes(root->left, code + "0");
    generate_codes(root->right, code + "1");
}