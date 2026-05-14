#include "../include/compressor.h"
#include "iostream"

int main () {
    HuffmanCompressor hc;
    hc.compress("data/small.txt", "data/output.huff");
    hc.decompress("data/output.huff", "data/decomp.txt");

    int diff_status = system("diff -s data/small.txt data/decomp.txt");

    if (diff_status == 0) {
        std::cout << "its a great success!" << std::endl;
    } else {
        std::cout << "you failed :(" << std::endl;
    }

    return 0;
}