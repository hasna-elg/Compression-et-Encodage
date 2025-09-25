 
#pragma once
#define _USE_MATH_DEFINES
#include <cmath>
#include <vector>
#include <cstddef>

namespace encoding {
    namespace lossly {
        /*
        //cette structe utilise les meme formules mathematique que l'enoncé
struct DiscreteCosinus {
    template<typename D, typename R>
    static std::vector<R> encode(std::vector<D> const& source, std::size_t const& nb_coefs) {
        if (source.empty()) {
            return std::vector<R>();
        }

        std::vector<R> res(nb_coefs);
        for (std::size_t i = 0; i < nb_coefs; ++i) {
            res[i] = static_cast<R>(source[0]);
            for (std::size_t j = 1; j < source.size(); ++j) {
                res[i] += static_cast<R>(source[j] * std::cos(2 * M_PI * i * j / source.size()));
            }
        }
        return res;
    }

    template<typename D, typename R>
    static std::vector<D> decode(std::vector<R> const& encoded, std::size_t const size) {
        if (encoded.empty()) {
            return std::vector<D>();
        }

        std::vector<D> res(size);
        std::size_t nb_coefs = encoded.size();

        for (std::size_t i = 0; i < size; ++i) {
            res[i] = static_cast<D>(encoded[0]);
            for (std::size_t j = 1; j < nb_coefs; ++j) {
                double theta = (2 * M_PI * j * i) / size;
                res[i] += static_cast<D>(encoded[j] * std::cos(theta));
            }
            res[i] /= static_cast<D>(nb_coefs);
        }
        return res;
    }
};*/
   struct DiscreteCosinus {
    template<typename D, typename R>
    static std::vector<R> encode(std::vector<D> const& source, std::size_t const& nb_coefs) {
        if (source.empty()) {
            return std::vector<R>();
        }

        std::vector<R> res(nb_coefs);
        std::size_t N = source.size();
        for (std::size_t k = 0; k < nb_coefs; ++k) {
            R sum = 0;
            for (std::size_t n = 0; n < N; ++n) {
                sum += static_cast<R>(source[n] * std::cos((M_PI / N) * (n + 0.5) * k));
            }
            res[k] = sum * (k == 0 ? std::sqrt(1.0 / N) : std::sqrt(2.0 / N));
        }
        return res;
    }

    template<typename D, typename R>
    static std::vector<D> decode(std::vector<R> const& encoded, std::size_t const size) {
        if (encoded.empty()) {
            return std::vector<D>();
        }

        std::vector<D> res(size);
        std::size_t N = size;
        std::size_t nb_coefs = encoded.size();

        for (std::size_t n = 0; n < N; ++n) {
            R sum = encoded[0] * std::sqrt(1.0 / N);
            for (std::size_t k = 1; k < nb_coefs; ++k) {
                sum += encoded[k] * std::sqrt(2.0 / N) * std::cos((M_PI / N) * (n + 0.5) * k);
            }
            res[n] = static_cast<D>(sum);
        }
        return res;
    }
};
     



      

   class DiscreteFourier {
public:
    template <typename D, typename R>
    static std::pair<std::vector<R>, std::vector<R>> encode(const std::vector<D>& source) {
        std::size_t n = source.size();
        std::vector<R> real(n, 0);
        std::vector<R> imag(n, 0);

        for (std::size_t k = 0; k < n; ++k) {
            for (std::size_t t = 0; t < n; ++t) {
                double theta = (2 * M_PI * k * t) / n;
                real[k] += static_cast<R>(source[t]) * cos(theta);
                imag[k] += static_cast<R>(source[t]) * sin(theta);
            }
        }
        return {real, imag};
    }

    template <typename D, typename R>
    static std::vector<D> decode(const std::pair<std::vector<R>, std::vector<R>>& encoded, std::size_t size) {
        assert(!encoded.first.empty() && !encoded.second.empty() && encoded.first.size() == encoded.second.size());

        std::vector<D> res(size, 0);
        for (std::size_t i = 0; i < size; ++i) {
            for (std::size_t j = 0; j < encoded.first.size(); ++j) {
                double theta = (2 * M_PI * j * i) / encoded.first.size();
                res[i] += static_cast<D>(encoded.first[j]) * cos(theta) + static_cast<D>(encoded.second[j]) * sin(theta);
            }
            
            res[i] /= static_cast<D>(encoded.first.size());
        }
        return res;
    }
};



    struct Quantization {
    using get_quantum_t = std::function<double(std::size_t)>;

    template<typename D>
    static std::vector<int> encode(std::vector<D> const& source, double const quantum) {
        std::vector<int> res(source.size());
        for (std::size_t i = 0; i < source.size(); ++i) {
            res[i] = std::round(source[i] / quantum);
        }
        return res;
    }

    template<typename D>
    static std::vector<D> decode(std::vector<int> const& source, double const quantum) {
        std::vector<D> res(source.size());
        for (std::size_t i = 0; i < source.size(); ++i) {
            res[i] = static_cast<D>(source[i] * quantum);
        }
        return res;
    }

    template<typename D>
    static std::vector<int> encode(std::vector<D> const& source, get_quantum_t get_quantum) {
        std::vector<int> res(source.size());
        for (std::size_t i = 0; i < source.size(); ++i) {
            res[i] = std::round(source[i] / get_quantum(i));
        }
        return res;
    }

    template<typename D>
    static std::vector<D> decode(std::vector<int> const& source, get_quantum_t get_quantum) {
        std::vector<D> res(source.size());
        for (std::size_t i = 0; i < source.size(); ++i) {
            res[i] = static_cast<D>(source[i] * get_quantum(i));
        }
        return res;
    }
};
    
}}