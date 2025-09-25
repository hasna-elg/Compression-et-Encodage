  
#pragma once
#include <variant>
#include <cassert>
#include <vector>
#include <unordered_map>
#include <utility>
#include <memory>
#include <algorithm>
#include "utils.hpp"

namespace encoding {
namespace lossless {

struct CompressRepeating {
    template<typename D>
    
  
static std::pair<std::vector<std::pair<D, std::size_t>>, std::size_t> 
encode(std::vector<D> const& source, D const& repeating) {
    std::vector<std::pair<D, std::size_t>> result;
    std::size_t count = 0;

    for (const auto& item : source) {
        if (item == repeating) {
            ++count; 
        } else {
            
            result.emplace_back(item, count);
            count = 0; 
        }
    }

    
    return std::make_pair(result, count);
}


    template<typename D>
    static std::vector<D> decode(
        std::vector<std::pair<D, std::size_t>> const& encoded,
        std::size_t const count_end,
        D const& repeating
    ) {
        std::vector<D> decoded;

        for (const auto& pair : encoded) {
            decoded.insert(decoded.end(), pair.second, repeating);
            decoded.push_back(pair.first);
        }

        decoded.insert(decoded.end(), count_end, repeating);

        return decoded;
    }
};

struct Huffman {
    template<typename D>
    static std::pair<std::unique_ptr<utils::WeightedBinaryTree<std::size_t, D>>, std::vector<bool>>
    encode(std::vector<D> const& source, bool add_dummy) {
        std::unordered_map<D, std::size_t> occurrences;
        for (const auto& data : source) {
            ++occurrences[data];
        }

        std::vector<std::unique_ptr<utils::WeightedBinaryTree<std::size_t, D>>> trees;
        for (const auto& [data, count] : occurrences) {
            trees.push_back(utils::WeightedBinaryTree<std::size_t, D>::leaf(count, data));
        }

        while (trees.size() > 1) {
            std::sort(trees.begin(), trees.end(), 
                [](const auto& a, const auto& b) { return a->get_weight() > b->get_weight(); });
            
            auto right = std::move(trees.back());
            trees.pop_back();
            auto left = std::move(trees.back());
            trees.pop_back();
            
            trees.push_back(utils::WeightedBinaryTree<std::size_t, D>::complex(std::move(left), std::move(right)));
        }

        auto huffman_tree = std::move(trees.front());

       if (add_dummy && huffman_tree) {
    auto current = huffman_tree.get();
    while (current->is_complex() && current->get_right().is_complex()) {
        current = const_cast<utils::WeightedBinaryTree<std::size_t, D>*>(&(current->get_right()));
    }
    if (current->is_complex()) {
        current->add_dummy();
    } else {
        
        auto new_node = utils::WeightedBinaryTree<std::size_t, D>::complex(
            std::unique_ptr<utils::WeightedBinaryTree<std::size_t, D>>(current),
            utils::WeightedBinaryTree<std::size_t, D>::leaf(0, D{})
        );
        huffman_tree = std::move(new_node);
    }
}

        std::unordered_map<D, std::vector<bool>> codes;
        std::function<void(const utils::WeightedBinaryTree<std::size_t, D>&, std::vector<bool>&)> traverse = 
            [&codes, &traverse](const utils::WeightedBinaryTree<std::size_t, D>& node, std::vector<bool>& current_code) {
                if (node.is_leaf()) {
                    codes[node.get_data()] = current_code;
                } else {
                    current_code.push_back(false);
                    traverse(node.get_left(), current_code);
                    current_code.back() = true;
                    traverse(node.get_right(), current_code);
                    current_code.pop_back();
                }
            };
        std::vector<bool> current_code;
        traverse(*huffman_tree, current_code);

        std::vector<bool> encoded_data;
        for (const auto& data : source) {
            encoded_data.insert(encoded_data.end(), codes[data].begin(), codes[data].end());
        }

        return {std::move(huffman_tree), encoded_data};
    }

    template<typename D>
    static std::vector<D> decode(const utils::WeightedBinaryTree<std::size_t, D>& tree, std::vector<bool> const& encoded) {
        std::vector<D> result;
        const utils::WeightedBinaryTree<std::size_t, D>* current_node = &tree;

        for (bool bit : encoded) {
            if (current_node->is_complex()) {
                current_node = bit ? &(current_node->get_right()) : &(current_node->get_left());
            }

            if (current_node->is_leaf()) {
                result.push_back(current_node->get_data());
                current_node = &tree;
            }
        }

        return result;
    }
    
};


struct LZ77 {
    template<typename D>
    static std::vector<std::variant<D, std::pair<std::size_t, std::size_t>>>
    encode(std::vector<D> const& source, D const& unit, std::size_t const buffer_size, std::size_t const chunk_size) {
        assert(chunk_size < buffer_size && "chunk_size doit être inférieur à buffer_size");

        std::vector<std::variant<D, std::pair<std::size_t, std::size_t>>> result;
        std::vector<D> buffer;

        std::size_t current = 0;
        while (current < source.size()) {
            std::size_t max_chunk = std::min(chunk_size, source.size() - current);
            std::vector<D> chunk(source.begin() + current, source.begin() + current + max_chunk);

            auto match = utils::find_match(buffer, chunk);

            if (match && match->second > 0) {
                result.push_back(*match);
                for (std::size_t i = 0; i < match->second; ++i) {
                    buffer.push_back(source[current + i]);
                    if (buffer.size() > buffer_size) buffer.erase(buffer.begin());
                }
                current += match->second;
            } else {
                result.push_back(source[current]);
                buffer.push_back(source[current]);
                if (buffer.size() > buffer_size) buffer.erase(buffer.begin());
                current++;
            }
        }

        return result;
    }

    template<typename D>
    static std::vector<D> decode(
        std::vector<std::variant<D, std::pair<std::size_t, std::size_t>>> const& encoded,
        D const& unit,
        std::size_t const buffer_size,
        std::size_t const chunk_size
    ) {
        std::vector<D> result;
        
        for (const auto& token : encoded) {
            if (std::holds_alternative<D>(token)) {
                result.push_back(std::get<D>(token));
            } else {
                auto [offset, length] = std::get<std::pair<std::size_t, std::size_t>>(token);
                std::size_t start = result.size() - offset;
                for (std::size_t i = 0; i < length; ++i) {
                    result.push_back(result[start + i]);
                }
            }
        }

        return result;
    }
};

} 
} 