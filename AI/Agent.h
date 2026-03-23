#pragma once

#include "nTupleSet.h"

struct Agent
{
	Agent(nTupleSet& _nTupleSet);

	int evaluateStateEpsilonGreedy(const std::array<std::array<int, 16>, 4>& _boardValues,
					const std::array<bool, 4>& legal, double _epsilon, double _A, double _B);

	std::tuple<int, int> evaluateState(const std::array<std::array<int, 16>, 4>& _boardValues,
		const std::array<bool, 4>& legal, double A, double B);

private:
	nTupleSet& tupleSet;
};