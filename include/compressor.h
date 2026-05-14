#pragma once
#include <string>
#include <memory>
#include <unordered_map>
#include <map>

struct Node {
    char ch;
    int freq;
    std::shared_ptr<Node> left;
    std::shared_ptr<Node> right;

    Node(char character, int frequency) : ch(character), freq(frequency), left(nullptr), right(nullptr) {}
};

struct Compare {
    bool operator()(std::shared_ptr<Node> l, std::shared_ptr<Node> r) {
        return l->freq > r->freq;
    }
};

class HuffmanCompressor {
public:
    void compress(const std::string& input_file, const std::string& output_file);
    void decompress(const std::string& input_file, const std::string& output_file);
private:
    std::unordered_map<char, std::string> huffman_codes;
    std::shared_ptr<Node> build_tree(const std::map<char,int>& frequencies);
    void generate_codes(std::shared_ptr<Node> root, std::string code);
};