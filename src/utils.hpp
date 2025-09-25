
#ifndef UTILS_HPP
#define UTILS_HPP
#include <optional>
#include <vector>
#include <unordered_map>
#include <utility>
#include <variant>
#include <memory>
#include <stdexcept>

namespace utils {

template<typename W, typename D>
class WeightedBinaryTree {
private:
    W m_weight;
    std::variant<D, std::pair<std::unique_ptr<WeightedBinaryTree<W, D>>, std::unique_ptr<WeightedBinaryTree<W, D>>>> m_content;

public:
    WeightedBinaryTree(W weight, std::variant<D, std::pair<std::unique_ptr<WeightedBinaryTree<W, D>>, std::unique_ptr<WeightedBinaryTree<W, D>>>> content)
        : m_weight(weight), m_content(std::move(content)) {}

    static std::unique_ptr<WeightedBinaryTree<W, D>> leaf(W weight, D data) {
        return std::make_unique<WeightedBinaryTree<W, D>>(weight, std::move(data));
    }

    static std::unique_ptr<WeightedBinaryTree<W, D>> complex(
        std::unique_ptr<WeightedBinaryTree<W, D>> left, 
        std::unique_ptr<WeightedBinaryTree<W, D>> right) {
        W new_weight = left->get_weight() + right->get_weight();
        return std::make_unique<WeightedBinaryTree<W, D>>(
            new_weight, 
            std::make_pair(std::move(left), std::move(right))
        );
    }

    bool is_leaf() const {
        return std::holds_alternative<D>(m_content);
    }

    bool is_complex() const {
        return !is_leaf();
    }

    W get_weight() const {
        return m_weight;
    }

    const D& get_data() const {
        if (!is_leaf()) {
            throw std::runtime_error("Not a leaf node");
        }
        return std::get<D>(m_content);
    }

    const WeightedBinaryTree<W, D>& get_left() const {
        if (!is_complex()) {
            throw std::runtime_error("Not a complex node");
        }
        return *std::get<std::pair<std::unique_ptr<WeightedBinaryTree<W, D>>, std::unique_ptr<WeightedBinaryTree<W, D>>>>(m_content).first;
    }

    const WeightedBinaryTree<W, D>& get_right() const {
        if (!is_complex()) {
            throw std::runtime_error("Not a complex node");
        }
        return *std::get<std::pair<std::unique_ptr<WeightedBinaryTree<W, D>>, std::unique_ptr<WeightedBinaryTree<W, D>>>>(m_content).second;
    }

    void add_dummy() {
    if (is_leaf()) {
        throw std::runtime_error("Cannot add dummy to a leaf node");
    }
    auto& pair = std::get<std::pair<std::unique_ptr<WeightedBinaryTree<W, D>>, std::unique_ptr<WeightedBinaryTree<W, D>>>>(m_content);
    if (!pair.second) {
        pair.second = leaf(0, D{});
    } else {
        pair.second = complex(std::move(pair.second), leaf(0, D{}));
    }
}

    bool operator<(const WeightedBinaryTree<W, D>& other) const {
        return m_weight < other.m_weight;
    }

    bool operator>(const WeightedBinaryTree<W, D>& other) const {
        return m_weight > other.m_weight;
    }

    
    WeightedBinaryTree(const WeightedBinaryTree&) = delete;
    WeightedBinaryTree& operator=(const WeightedBinaryTree&) = delete;

   
    WeightedBinaryTree(WeightedBinaryTree&&) = default;
    WeightedBinaryTree& operator=(WeightedBinaryTree&&) = default;
};

template<typename D>


std::optional<std::pair<std::size_t, std::size_t>> find_match(const std::vector<D>& buffer, const std::vector<D>& chunk) {
    std::optional<std::pair<std::size_t, std::size_t>> best_match;
    
    for (int i = buffer.size() - 1; i >= 0; --i) {
        std::size_t match_length = 0;
        while (match_length < chunk.size() && 
               i + match_length < buffer.size() && 
               buffer[i + match_length] == chunk[match_length]) {
            ++match_length;
        }
        
        if (match_length > 0 && (!best_match || match_length > best_match->second)) {
            best_match = std::make_pair(buffer.size() - i, match_length);
        }
    }
    
    return best_match;
}

template<typename D>
void vector_shift(std::vector<D> const& source, std::vector<D>& windows, std::size_t const length) {
    if (length >= windows.size()) {
        windows = std::vector<D>(source.begin(), source.begin() + std::min(length, source.size()));
    } else {
        windows.erase(windows.begin(), windows.begin() + length);
        windows.insert(windows.end(), source.begin(), source.begin() + std::min(length, source.size()));
    }
}

} 

#endif