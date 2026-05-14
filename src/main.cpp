#include "../include/compressor.h"
#include "iostream"

int main (int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Usage:" << argv[0] << " <compress|decompress> <input_file> <output_file>\n";
        return 1;
    }
    
    std::string mode = argv[1];
    std::string input_file = argv[2];
    std::string output_file = argv[3];
    
    HuffmanCompressor hc;
    
    if (mode == "compress") {
        std::cout << "Compressing " << input_file << "\n";
        hc.compress(input_file, output_file);
        std::cout << "finished \n";
    } else if (mode == "decompress") {
        std::cout << "Decompressing " << input_file << "\n";
        hc.decompress(input_file, output_file);
        std::cout << "finished \n";
    } else {
        std::cerr << "Usage:" << argv[0] << " <compress|decompress> <input_file> <output_file>\n";
        return 1;    
    }

    return 0;
}