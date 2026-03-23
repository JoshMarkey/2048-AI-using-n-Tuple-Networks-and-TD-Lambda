#include "nTupleSet.h"
#include <random>
#include <iostream>
#include <algorithm>
#include "SymmetryUtils.h"
#include <fstream>


nTupleSet::nTupleSet()
{
}

void nTupleSet::AddPattern(const std::vector<int>& positions, int base)
{
    nTuplePattern p(positions, base);
    int lutSize = p.lutSize();
    patterns.push_back(std::move(p));

    positiveWeights.emplace_back(lutSize);
    auto& posTable = positiveWeights.back();
    for (int i = 0; i < lutSize; ++i) {
        posTable[i] = 1000;
    }

    negativeWeights.emplace_back(lutSize);
    auto& negTable = negativeWeights.back();
    for (int i = 0; i < lutSize; ++i) {
        negTable[i] = 1000;
    }

    eligibilityPos.emplace_back(lutSize, 0.0);
    eligibilityNeg.emplace_back(lutSize, 0.0);

    patternLocks.emplace_back(std::make_unique<std::mutex>());
}


void nTupleSet::AddPattern(const std::vector<std::vector<int>>& positions, int base)
{
    for (const auto& pos : positions) 
        AddPattern(pos, base);
}

std::tuple<double, double, int> nTupleSet::Evaluate(const std::array<int, 16>& _boardVals)
{
	double sumPos = 0;
	double sumNeg = 0;

    int newAccessCount = 0;

	for (int patternIndex = 0; patternIndex < patterns.size(); patternIndex++)
	{
		int encodedIndex = patterns[patternIndex].Encode(_boardVals);


        //Init to 1000 to know whether we have encounterd it before
        if (positiveWeights[patternIndex][encodedIndex] == 1000)
        {
            newAccessCount+=1;
            continue;
        }
        sumPos += positiveWeights[patternIndex][encodedIndex];
        sumNeg += negativeWeights[patternIndex][encodedIndex];
	}

	return std::tuple<double, double, int>{sumPos, sumNeg, newAccessCount};
}

void nTupleSet::Update(
    const std::array<int, 16>& _boardVals, double _targetPos, double _targetNeg, double _alphaPos, double _alphaNeg)
{
    const double minError = 1e-5;
    const double weightBound = 30.0;

    int newAccessCount = 0;

    for (size_t pid = 0; pid < patterns.size(); ++pid)
    {
        int lutIndex = patterns[pid].Encode(_boardVals);

        double& wPos = positiveWeights[pid][lutIndex];
        double& wNeg = negativeWeights[pid][lutIndex];


        //By setting to 1000 by default, I can detect whether this state has been trained at all
        if (wPos == 1000)
        {
            wNeg = randWeight();
            wPos = randWeight();
        }

        double posError = _targetPos - wPos;
        double negError = _targetNeg - wNeg;

        std::lock_guard<std::mutex> guard(*patternLocks[pid]);

        if (std::abs(posError) > minError) {
            double delta = _alphaPos * posError;
            wPos = clamp(wPos + delta, -weightBound, weightBound);
        }

        if (std::abs(negError) > minError) {
            double delta = _alphaNeg * negError;
            wNeg = clamp(wNeg + delta, -weightBound, weightBound);
        }
    }

}

void nTupleSet::UpdateTDLambda(const std::array<int, 16>& features, double tdErrorPos, double tdErrorNeg,
    double alphaPos, double alphaNeg, double gammaPos, double gammaNeg, double lambda)
{
    for (size_t pid = 0; pid < patterns.size(); ++pid) {
        int index = patterns[pid].Encode(features);

        //Update eligibility traces
        eligibilityPos[pid][index] = gammaPos * lambda * eligibilityPos[pid][index] + 1.0;
        eligibilityNeg[pid][index] = gammaNeg * lambda * eligibilityNeg[pid][index] + 1.0;

        //Lock before updating weights
        std::lock_guard<std::mutex> guard(*patternLocks[pid]);

        if (positiveWeights[pid][index] == 1000)
        {
            positiveWeights[pid][index] = randWeight();
            negativeWeights[pid][index] = randWeight();
        }

        //Apply updates
        positiveWeights[pid][index] += alphaPos * tdErrorPos * eligibilityPos[pid][index];
        negativeWeights[pid][index] += alphaNeg * tdErrorNeg * eligibilityNeg[pid][index];
    }
}


double nTupleSet::randWeight() {
    return ((double)std::rand() / RAND_MAX) * 0.4 + 0.1;
}


double nTupleSet::clamp(double value, double minVal, double maxVal) {
    if (value < minVal) return minVal;
    if (value > maxVal) return maxVal;
    return value;
}


void nTupleSet::RescaleWeights(double maxAbsWeight)
{
    //Find the current maximum absolute weight across both streams
    double globalMax = 0.0;
    for (size_t p = 0; p < positiveWeights.size(); ++p) {
        const auto& posTable = positiveWeights[p];
        const auto& negTable = negativeWeights[p];
        for (size_t i = 0; i < posTable.size(); ++i) {
            double wPos = posTable[i];
            double wNeg = negTable[i];
            if (wPos == 1000)
                continue;
            globalMax = std::max(globalMax, std::abs(wPos));
            globalMax = std::max(globalMax, std::abs(wNeg));
        }
    }

    //If already within the bound (or empty), do nothing
    if (globalMax <= maxAbsWeight || globalMax == 0.0) {
        return;
    }

    //Compute the scaling factor
    double scale = maxAbsWeight / globalMax;

    //Apply scaling to both positive and negative luts
    for (size_t p = 0; p < positiveWeights.size(); ++p) {
        auto& posTable = positiveWeights[p];
        auto& negTable = negativeWeights[p];
        for (size_t i = 0; i < posTable.size(); ++i) {
            if (posTable[i] == 1000)
                continue;
            posTable[i] *= scale;
            negTable[i] *= scale;
        }
    }
}


nTupleSet::nTupleSet(const nTupleSet& other)
{

    patterns = other.patterns;
    positiveWeights = other.positiveWeights;
    negativeWeights = other.negativeWeights;

    eligibilityPos = other.eligibilityPos;
    eligibilityNeg = other.eligibilityNeg;

    for (size_t i = 0; i < patterns.size(); ++i)
        patternLocks.emplace_back(std::make_unique<std::mutex>());
}

void nTupleSet::ResetTraces() {
    for (auto& vec : eligibilityPos)
        std::fill(vec.begin(), vec.end(), 0.0);
    for (auto& vec : eligibilityNeg)
        std::fill(vec.begin(), vec.end(), 0.0);
}


std::pair<double, double> nTupleSet::EvaluateSym(const std::array<int, 16>& features)
{
    auto p = Evaluate(features);
    return { std::get<0>(p), std::get<1>(p) };
}

void nTupleSet::SaveToFile(const std::string& filePath)
{
    std::lock_guard<std::mutex> lock(saveLoadMutex);
    std::ofstream outFile(filePath);
    if (!outFile.is_open()) {
        std::cerr << "Failed to open file for saving: " << filePath << std::endl;
        return;
    }

    outFile << "nTupleSet\n";
    outFile << patterns.size() << "\n";

    for (size_t i = 0; i < patterns.size(); ++i) {
        const auto& pattern = patterns[i];
        const auto& posWeights = positiveWeights[i];
        const auto& negWeights = negativeWeights[i];

        const std::vector<int>& positions = pattern.GetPositions();
        outFile << positions.size();
        for (int index : positions) {
            outFile << " " << index;
        }
        outFile << "\n";

        for (double w : posWeights) {
            outFile << w << " ";
        }
        outFile << "\n";

        for (double w : negWeights) {
            outFile << w << " ";
        }
        outFile << "\n";
    }

    outFile.close();
}

void nTupleSet::LoadFromFile(const std::string& filePath)
{
    std::lock_guard<std::mutex> lock(saveLoadMutex);
    std::ifstream inFile(filePath);
    if (!inFile.is_open()) {
        std::cerr << "Failed to open file for loading: " << filePath << std::endl;
        return;
    }

    std::string header;
    inFile >> header;
    if (header != "nTupleSet") {
        std::cerr << "Invalid file format!" << std::endl;
        return;
    }

    size_t numPatterns;
    inFile >> numPatterns;

    //Clear current state
    patterns.clear();
    positiveWeights.clear();
    negativeWeights.clear();
    eligibilityPos.clear();
    eligibilityNeg.clear();
    patternLocks.clear();

    for (size_t i = 0; i < numPatterns; ++i) {
        size_t posSize;
        inFile >> posSize;

        std::vector<int> positions(posSize);
        for (size_t j = 0; j < posSize; ++j) {
            inFile >> positions[j];
        }

        //Reconstruct the pattern
        int base = 16;
        nTuplePattern pattern(positions, base);
        int lutSize = pattern.lutSize();

        std::vector<double> posWeights(lutSize);
        for (int j = 0; j < lutSize; ++j) {
            inFile >> posWeights[j];
        }

        std::vector<double> negWeights(lutSize);
        for (int j = 0; j < lutSize; ++j) {
            inFile >> negWeights[j];
        }

        patterns.push_back(std::move(pattern));
        positiveWeights.push_back(std::move(posWeights));
        negativeWeights.push_back(std::move(negWeights));

        eligibilityPos.emplace_back(lutSize, 0.0);
        eligibilityNeg.emplace_back(lutSize, 0.0);
        patternLocks.emplace_back(std::make_unique<std::mutex>());
    }

    inFile.close();
}




void nTupleSet::UpdateSym(
    const std::array<int, 16>& features,
    double tdErrorPos, double tdErrorNeg,
    double alphaPos, double alphaNeg,
    double gammaPos, double gammaNeg,
    double lambda)
{
    auto syms = allSymmetries(features);
    for (auto& f : syms) {
        UpdateTDLambda(f,
            tdErrorPos, tdErrorNeg,
            alphaPos, alphaNeg,
            gammaPos, gammaNeg,
            lambda);
    }
}

void nTupleSet::UpdateSymTD0(
    const std::array<int, 16>& features,
    double tdErrorPos,
    double tdErrorNeg,
    double alphaPos,
    double alphaNeg)
{
    auto syms = allSymmetries(features);
    for (const auto& sym : syms) {
        UpdateSingleStep(sym, tdErrorPos, tdErrorNeg, alphaPos, alphaNeg);
    }
}

void nTupleSet::UpdateSingleStep(
    const std::array<int, 16>& features,
    double tdErrorPos,
    double tdErrorNeg,
    double alphaPos,
    double alphaNeg)
{
    for (size_t i = 0; i < patterns.size(); ++i) {
        //Use Encode to get the LUT index for the pattern
        int index = patterns[i].Encode(features);

        if (positiveWeights[i][index] == 1000)
        {
            positiveWeights[i][index] = randWeight();
            negativeWeights[i][index] = randWeight();
        }

        //TD(0) update to both streams
        positiveWeights[i][index] += alphaPos * tdErrorPos;
        negativeWeights[i][index] += alphaNeg * tdErrorNeg;
    }
}


