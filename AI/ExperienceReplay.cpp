#include "ExpierenceReplay.h"
#include <algorithm>

ExperienceReplayBuffer::ExperienceReplayBuffer(size_t maxSize)
    : maxSize(maxSize), rng(std::random_device{}()) {}

//Add an experience to the buffer, pop oldest if full
void ExperienceReplayBuffer::Add(const Experience& experience) {
    if (buffer.size() >= maxSize)
        buffer.pop_front();
    buffer.push_back(experience);
}

//Sample a random batch from the buffer
std::vector<Experience> ExperienceReplayBuffer::Sample(size_t batchSize) {
    std::vector<Experience> samples;
    if (buffer.empty())
        return samples;

    batchSize = std::min(batchSize, buffer.size());
    std::sample(buffer.begin(), buffer.end(), std::back_inserter(samples), batchSize, rng);
    return samples;
}

//Return number of stored experiences
size_t ExperienceReplayBuffer::Size() const {
    return buffer.size();
}

//Check if a batch of given size can be sampled
bool ExperienceReplayBuffer::CanSample(size_t batchSize) const {
    return buffer.size() >= batchSize;
}
