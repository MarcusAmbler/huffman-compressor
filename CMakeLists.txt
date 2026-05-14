cmake_minimum_required(VERSION 3.10)
project(HuffmanCompressor)

set(CMAKE_CXX_STANDARD 17)

add_executable(huffman src/main.cpp src/compressor.cpp)