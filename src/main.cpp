#include "../include/compressor.h"
#include "iostream"

int main () {
    HuffmanCompressor hc;
    hc.compress("data/small.txt", "data/output.huff");
    hc.decompress("data/output.huff", "data/decomp.txt");

    return 0;
}