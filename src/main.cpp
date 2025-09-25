#include <iostream>
#include <vector>
#include <string>
#include "encoding_lossly.hpp"
#include "encoding_lossless.hpp"
#include "utils.hpp"




void printEncoded(const std::vector<std::variant<char, std::pair<std::size_t, std::size_t>>>& encoded) {
    for (const auto& token : encoded) {
        if (std::holds_alternative<char>(token)) {
            std::cout << std::get<char>(token);
        } else {
            auto [offset, length] = std::get<std::pair<std::size_t, std::size_t>>(token);
            std::cout << "(" << offset << "," << length << ")";
        }
    }
    std::cout << std::endl;
}

void printBits(const std::vector<bool>& bits) {
    for (bool bit : bits) {
        std::cout << (bit ? '1' : '0');
    }
    std::cout << std::endl;
}

void printTree(const utils::WeightedBinaryTree<std::size_t, char>* node, std::string prefix = "", bool isLeft = true) {
    if (node != nullptr) {
        std::cout << prefix;
        std::cout << (isLeft ? "├──" : "└──" );
        if (node->is_leaf()) {
            std::cout << "Leaf(" << node->get_data() << ":" << node->get_weight() << ")" << std::endl;
        } else {
            std::cout << "Node(" << node->get_weight() << ")" << std::endl;
            printTree(&(node->get_left()), prefix + (isLeft ? "│   " : "    "), true);
            printTree(&(node->get_right()), prefix + (isLeft ? "│   " : "    "), false);
        }
    }
}

int main() {
    // Test DiscreteCosinus
    std::cout << "Testing DiscreteCosinus:\n";
    std::vector<double> source_cosinus = {1.0, 2.0, 3.0, 4.0, 5.0};
    std::size_t nb_coefs_cosinus = 3;
    
    auto encoded_cosinus = encoding::lossly::DiscreteCosinus::encode<double, double>(source_cosinus, nb_coefs_cosinus);
    auto decoded_cosinus = encoding::lossly::DiscreteCosinus::decode<double, double>(encoded_cosinus, source_cosinus.size());
    
    std::cout << "Original: ";
    for (const auto& val : source_cosinus) std::cout << val << " ";
    std::cout << "\nEncoded: ";
    for (const auto& val : encoded_cosinus) std::cout << val << " ";
    std::cout << "\nDecoded: ";
    for (const auto& val : decoded_cosinus) std::cout << val << " ";
    std::cout << "\n\n";
    
    // Test DiscreteFourier
    std::cout << "Testing DiscreteFourier:\n";
    std::vector<double> signal = {1, 2, 3, 4, 5, 6, 7, 8};
    std::size_t nb_coefs = signal.size();

    std::pair<std::vector<double>, std::vector<double>> encoded_dft = encoding::lossly::DiscreteFourier::encode<double, double>(signal);
    std::vector<double> decoded_dft = encoding::lossly::DiscreteFourier::decode<double, double>(encoded_dft, signal.size());

    std::cout << "DFT Encoded coefficients: ";
    for (double coeff : encoded_dft.first) {
        std::cout << coeff << " ";
    }
    std::cout << std::endl;

    std::cout << "DFT Decoded signal: ";
    for (double value : decoded_dft) {
        std::cout << value << " ";
    }
    std::cout << std::endl;

    // Test Quantization
    std::cout << "Testing Quantization:\n";
    std::vector<double> source_quant = {1.2, 2.7, 3.5, 4.1, 5.9};
    double quantum = 0.5;
    
    auto encoded_quant = encoding::lossly::Quantization::encode(source_quant, quantum);
    auto decoded_quant = encoding::lossly::Quantization::decode<double>(encoded_quant, quantum);
    
    std::cout << "Original: ";
    for (const auto& val : source_quant) std::cout << val << " ";
    std::cout << "\nEncoded: ";
    for (const auto& val : encoded_quant) std::cout << val << " ";
    std::cout << "\nDecoded: ";
    for (const auto& val : decoded_quant) std::cout << val << " ";
    std::cout << "\n\n";

    // Test Quantization with custom quantum function
    std::cout << "Testing Quantization with custom quantum function:\n";
    auto get_quantum = [](std::size_t i) -> double { return 0.1 * (i + 1); };
    
    auto encoded_quant_custom = encoding::lossly::Quantization::encode(source_quant, get_quantum);
    auto decoded_quant_custom = encoding::lossly::Quantization::decode<double>(encoded_quant_custom, get_quantum);
    
    std::cout << "Original: ";
    for (const auto& val : source_quant) std::cout << val << " ";
    std::cout << "\nEncoded: ";
    for (const auto& val : encoded_quant_custom) std::cout << val << " ";
    std::cout << "\nDecoded: ";
    for (const auto& val : decoded_quant_custom) std::cout << val << " ";
    std::cout << "\n";

    // Test CompressRepeating
    std::cout << "Testing CompressRepeating:\n";
    
    std::vector<int> source_repeat = {1, 2, 2, 2, 3, 4, 4, 4, 4, 5};
    int repeating = 4;
    
    auto encoded_repeat = encoding::lossless::CompressRepeating::encode(source_repeat, repeating);
    auto decoded_repeat = encoding::lossless::CompressRepeating::decode(encoded_repeat.first, encoded_repeat.second, repeating);
    
    std::cout << "Original: ";
    for (int i : source_repeat) std::cout << i << " ";
    std::cout << "\n";
    
    std::cout << "Encoded:  ";
    for (const auto& pair : encoded_repeat.first) {
        std::cout << "(" << pair.first << "," << pair.second << ") ";
    }
    std::cout << "End count: " << encoded_repeat.second << "\n";
    
    std::cout << "Decoded:  ";
    for (int i : decoded_repeat) std::cout << i << " ";
    std::cout << "\n\n";

    // Test Huffman
     std::cout << "Testing  Huffman:\n";
    std::string input_huffman = "ABRACADABRA";
    std::vector<char> source_huffman(input_huffman.begin(), input_huffman.end());

    std::cout << "Original string: " << input_huffman << std::endl;

    auto [tree, encoded_huffman] = encoding::lossless::Huffman::encode(source_huffman, true);

    std::cout << "Huffman Tree:" << std::endl;
    printTree(tree.get());

    std::cout << "Encoded bits: ";
    printBits(encoded_huffman);

    std::vector<char> decoded_huffman = encoding::lossless::Huffman::decode(*tree, encoded_huffman);

    std::cout << "Decoded string: ";
    for (char c : decoded_huffman) {
        std::cout << c;
    }
    std::cout << std::endl;

    if (source_huffman == decoded_huffman) {
        std::cout << "Encoding and decoding successful!" << std::endl;
    } else {
        std::cout << "Error: decoded string doesn't match the original." << std::endl;
    }

    std::cout << "Original size: " << input_huffman.length() * 8 << " bits" << std::endl;
    std::cout << "Compressed size: " << encoded_huffman.size() << " bits" << std::endl;
    std::cout << "Compression ratio: " << (float)encoded_huffman.size() / (input_huffman.length() * 8) * 100 << "%" << std::endl;

    // Test LZ77
    std::cout << "Testing LZ77:\n";
    const std::size_t buffer_size = 8;
    const std::size_t chunk_size = 3;
    const char unit = '_';

    std::string test_string_lz77 = "ABRACADABRA";
    std::vector<char> source_lz77(test_string_lz77.begin(), test_string_lz77.end());

    std::cout << "Source: " << test_string_lz77 << std::endl;

    auto encoded_lz77 = encoding::lossless::LZ77::encode(source_lz77, unit, buffer_size, chunk_size);

    std::cout << "Encoded: ";
    printEncoded(encoded_lz77);

    auto decoded_lz77 = encoding::lossless::LZ77::decode(encoded_lz77, unit, buffer_size, chunk_size);

    std::cout << "Decoded: ";
    for (char c : decoded_lz77) {
        std::cout << c;
    }
    std::cout << std::endl;

    if (source_lz77 == decoded_lz77) {
        std::cout << "Encodage et décodage réussis !" << std::endl;
    } else {
        std::cout << "Erreur : le décodage ne correspond pas à la source." << std::endl;
    }
    return 0;
}