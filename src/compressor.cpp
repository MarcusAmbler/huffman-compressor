#include "../include/compressor.h"
#include "fstream"
#include "iostream"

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
 
    // test
    for (const auto& [c,f] : frequencies) {
        std::cout << "char : " << c << " , freq: " << f << std::endl;
    }
}