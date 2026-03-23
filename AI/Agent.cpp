#include "Agent.h"
#include <random>
#include <limits>
#include <vector>

Agent::Agent(nTupleSet& _nTupleSet) : tupleSet(_nTupleSet)
{
}

std::tuple<int, int> Agent::evaluateState(const std::array<std::array<int, 16>, 4>& _boardValues,
    const std::array<bool, 4>& legalMoves, double A, double B)
{
    // bestIndex = direction, bestScore = highest netScore seen so far
    std::pair<int, double> best{ 0, -std::numeric_limits<double>::infinity() };

    int newAccessed = 0;

    for (int i = 0; i < 4; ++i) {
        // Skip any move that didn't change the grid
        if (!legalMoves[i]) continue;

        // Evaluate positive and negative streams
        auto scores = tupleSet.Evaluate(_boardValues[i]);

        newAccessed += std::get<2>(scores);

        double netScore = (std::get<0>(scores) - std::get<1>(scores)) / (A*(B+ std::get<0>(scores) + std::get<1>(scores)));

        // If this legal move is better, remember it
        if (netScore > best.second) {
            best.first = i;
            best.second = netScore;
        }
    }

    return std::tuple<int, int>(best.first, newAccessed);
}

int Agent::evaluateStateEpsilonGreedy(
    const std::array<std::array<int, 16>, 4>& boardValues,
    const std::array<bool, 4>& legalMoves,
    double epsilon, double _A, double _B)
{
    //Pick a random legal move
    static thread_local std::mt19937        rng{ std::random_device{}() };
    std::uniform_real_distribution<double>  uniDist(0.0, 1.0);

    if (uniDist(rng) < epsilon) {
        //collect indices of legal moves
        std::vector<int> legals;
        for (int i = 0; i < 4; ++i) {
            if (legalMoves[i]) legals.push_back(i);
        }
        if (!legals.empty()) {
            std::uniform_int_distribution<int> idxDist(0, (int)legals.size() - 1);
            return legals[idxDist(rng)];
        }
        //if no legal moves, fall through to greedy
    }

    //Otherwise (or if no legals at random step), pick greedy best
    std::pair<int, double> best{ 0, -std::numeric_limits<double>::infinity() };

    for (int i = 0; i < 4; ++i) {
        if (!legalMoves[i]) continue;  //skip illegal moves

        auto scores = tupleSet.Evaluate(boardValues[i]);
        //double netScore = (std::get<0>(scores) - std::get<1>(scores)) / (_A * (_B + std::get<0>(scores) + std::get<1>(scores)));
        double netScore = std::get<0>(scores) - std::get<1>(scores);
        if (netScore > best.second) {
            best.first = i;
            best.second = netScore;
        }
    }

    return best.first;
}
