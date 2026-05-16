# C++ Huffman Compressor

A command-line file compression tool built from scratch in C++. 

I built this to get hands-on with raw byte manipulation and bitwise operations. It uses a standard Huffman tree algorithm ($O(N + K\log K)$) to pack bits losslessly. Because it reads raw bytes rather than relying on character types, it handles multi-byte UTF-8 text (like Māori macrons) out of the box without corrupting the data. 

I also ran into and fixed an interesting bug where `std::unordered_map`'s nondeterministic iteration was building mathematically different trees during decompression, so I swapped to `std::map` to force deterministic sorting and guarantee perfectly identical trees.

## Performance
Tested on large-scale text corpora:

| Dataset | Original Size | Compressed Size | Reduction |
|---|---|---|---|
| Large English Text | 4.4 MB | 2.6 MB | ~40% |
| Large Arabic Text | 1.3 MB | 663 KB | ~49% |

## Build
Built with CMake.

```bash
mkdir build && cd build
cmake ..
make
```

## Usage
```bash
./build/huffman compress data/small.txt data/out.huff
./build/huffman decompress data/out.huff data/restored.txt
```

## Next Steps
* **Chunked I/O Processing:** Transition from full in-memory buffering to chunked file reading to support compressing files larger than available system RAM.
* **Multithreading:** Parallelise the initial frequency analysis pass to improve processing throughput on large datasets.