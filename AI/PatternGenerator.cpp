#include "PatternGenerator.h"


static void addSnakePatterns(nTupleSet& set, const std::array<int, 16>& path, int k, int base) {
    for (int i = 0; i + k <= 16; ++i) {
        std::vector<int> p(path.begin() + i, path.begin() + i + k);
        set.AddPattern(p, base);
    }
}

void AddOptimalPatterns(nTupleSet& set, int base) {
    //17 patterns
    // 4 horizontal 4-tuples
    set.AddPattern({ 0,  1,  2,  3 }, base);
    set.AddPattern({ 4,  5,  6,  7 }, base);
    set.AddPattern({ 8,  9, 10, 11 }, base);
    set.AddPattern({ 12, 13, 14, 15 }, base);

    // 4 vertical 4-tuples
    set.AddPattern({ 0,  4,  8, 12 }, base);
    set.AddPattern({ 1,  5,  9, 13 }, base);
    set.AddPattern({ 2,  6, 10, 14 }, base);
    set.AddPattern({ 3,  7, 11, 15 }, base);

    // 9 distinct 2×2 squares
    set.AddPattern({ 0,  1,  4,  5 }, base);
    set.AddPattern({ 1,  2,  5,  6 }, base);
    set.AddPattern({ 2,  3,  6,  7 }, base);

    set.AddPattern({ 4,  5,  8,  9 }, base);
    set.AddPattern({ 5,  6,  9, 10 }, base);
    set.AddPattern({ 6,  7, 10, 11 }, base);

    set.AddPattern({ 8,  9, 12, 13 }, base);
    set.AddPattern({ 9, 10, 13, 14 }, base);
    set.AddPattern({ 10, 11, 14, 15 }, base);
}
