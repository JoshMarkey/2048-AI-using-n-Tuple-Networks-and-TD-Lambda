#pragma once
#pragma once

#include <array>
#include <vector>
#include <deque>
#include <random>

//This holds one experience from a game transition
struct Experience {
    std::array<int, 16> stateFeatures;
    double posReward;
    double negReward;
    std::array<int, 16> nextStateFeatures;
    bool terminal;
};

class ExperienceReplayBuffer {
public:
    ExperienceReplayBuffer(size_t maxSize);

    void Add(const Experience& experience);
    std::vector<Experience> Sample(size_t batchSize);
    size_t Size() const;
    bool CanSample(size_t batchSize) const;

private:
    size_t maxSize;
    std::deque<Experience> buffer;
    std::mt19937 rng;
};
