#pragma once

#include <array>
#include <vector>

inline std::array<int, 16> rotate90(const std::array<int, 16>& in) {
    std::array<int, 16> out;
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            out[c * 4 + (3 - r)] = in[r * 4 + c];
        }
    }
    return out;
}

inline std::array<int, 16> reflectHorizontal(const std::array<int, 16>& in) {
    std::array<int, 16> out;
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            out[r * 4 + (3 - c)] = in[r * 4 + c];
        }
    }
    return out;
}

inline std::vector<std::array<int, 16>> allSymmetries(const std::array<int, 16>& base) {
    std::vector<std::array<int, 16>> syms;
    syms.reserve(8);
    auto b = base;
    for (int i = 0; i < 4; ++i) {
        syms.push_back(b);
        syms.push_back(reflectHorizontal(b));
        b = rotate90(b);
    }
    return syms;
}