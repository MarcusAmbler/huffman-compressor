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
    
    std::ofstream outfile(output_file, std::ios::binary);
    infile.open(input_file, std::ios::binary);
    
    if (!infile.is_open()) {
        std::cerr << "Error: could not open file: " << input_file << std::endl;
    }
    
    // header information in the output file
    // total char
    // unique char
    // char1 f
    int total_count = 0;
    for (const auto [c,f] : frequencies) {
        total_count += f;
    }

    outfile << total_count << "\n";
    outfile << frequencies.size() << "\n";

    for (const auto [c,freq] : frequencies) {
        outfile << c << " " << freq << "\n";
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

void HuffmanCompressor::decompress(const std::string& input_file, const std::string& output_file) {
    std::ifstream infile(input_file, std::ios::binary);
    
    if (!infile.is_open()) {
        std::cerr << "Error: could not open file" << std::endl;
    }
    
    // read the header
    // header is of form:
    // total char
    // unique char
    // char1 freq1 
    // char2 ...
    int total_count;
    int unique_count;
    infile >> total_count;
    infile >> unique_count;
    
    char dummy,ch;
    int freq;
    std::unordered_map<char,int> frequencies;
    for (int i = 0; i < unique_count; ++i) {
        infile.get(dummy);  // previous new line
        infile.get(ch);     // character
        infile.get(dummy);  // space
        infile >> freq;     // freq
        
        frequencies[ch] = freq;
    }
    infile.get(dummy);  // previous new line
    
    // build the tree again to decode efficiently
    // for (const auto& [cha, freq] : frequencies) {
    //     std::cout << "char: " << cha << "freq: " << freq << std::endl;
    // }
    
    // decode to the output file
    std::ofstream outfile(output_file, std::ios::binary);
    std::shared_ptr<Node> root = build_tree(frequencies);
    std::shared_ptr<Node> curr = root;
    int decoded_count = 0;
    char byte;

    while (infile.get(byte) && decoded_count < total_count) {
        // for each bit in the byte
        unsigned char mask = 0b10000000;
        for (int i = 7; i >= 0; --i) {
            // traverse the tree by checking the current bit.
            if (mask & byte) {
                // 1, so we go to the right
                curr = curr->right;
            } else {
                curr = curr->left;
            }
            
            if (curr->right == nullptr && curr->left == nullptr) {
                // leaf node, thus we know it is a character by the structure of the huffman tree
                outfile.put(curr->ch);
                decoded_count++;
                curr = root;
                // break early otherwise will be traversing through the extra zeroes
                if (decoded_count == total_count) break;
            }
            
            mask >>= 1;
        }
    }

}

std::shared_ptr<Node> HuffmanCompressor::build_tree(const std::unordered_map<char,int>& frequencies) {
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
        return root;
    }
    return nullptr;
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