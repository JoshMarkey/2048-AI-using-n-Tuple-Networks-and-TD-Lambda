#pragma once
#include "nTuplePattern.h"
#include <vector>
#include <algorithm>
#include <mutex>

struct nTupleSet
{
	nTupleSet();


	void AddPattern(const std::vector<int>& _positions, int base);
	void AddPattern(const std::vector<std::vector<int>>& _positions, int base);

	void SaveToFile(const std::string& filePath);

	void LoadFromFile(const std::string& filePath);

	std::tuple<double, double, int> Evaluate(const std::array<int, 16>& _boardVals);

	void Update(const std::array<int, 16>& _boardVals, double _targetPos, double _targetNeg,
		double _alphaPos, double _alphaNeg);

	void UpdateTDLambda(const std::array<int, 16>& features, double tdErrorPos, double tdErrorNeg,
		double alphaPos, double alphaNeg, double gammaPos, double gammaNeg, double lambda);


	void RescaleWeights(double maxAbsWeight);

	nTupleSet(const nTupleSet& other);

	void ResetTraces();

	std::pair<double, double> EvaluateSym(const std::array<int, 16>& features);

	void UpdateSym(const std::array<int, 16>& features,
		double tdErrorPos, double tdErrorNeg,
		double alphaPos, double alphaNeg,
		double gammaPos, double gammaNeg,
		double lambda);

	void UpdateSymTD0(
		const std::array<int, 16>& features,
		double tdErrorPos,
		double tdErrorNeg,
		double alphaPos,
		double alphaNeg);

	void UpdateSingleStep(
		const std::array<int, 16>& features,
		double tdErrorPos,
		double tdErrorNeg,
		double alphaPos,
		double alphaNeg);



private:
	double randWeight();
	double clamp(double value, double minVal, double maxVal);
	std::vector<nTuplePattern> patterns;
	std::vector<std::vector<double>> positiveWeights;
	std::vector<std::vector<double>> negativeWeights;

	//For TD(l)
	std::vector<std::vector<double>> eligibilityPos;
	std::vector<std::vector<double>> eligibilityNeg;

	std::vector<std::unique_ptr<std::mutex>> patternLocks;

	std::mutex saveLoadMutex;

};