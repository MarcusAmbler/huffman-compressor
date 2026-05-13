#include "../include/compressor.h"
#include "iostream"

int main () {
    HuffmanCompressor hc;
    hc.compress("data/test.txt", "data/output.huff");

    return 0;
}