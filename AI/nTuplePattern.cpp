#include "nTuplePattern.h"
#include <cmath>

nTuplePattern::nTuplePattern(std::vector<int> _positions, int _base) :
	base(_base), positions(_positions)
{
	tableSize = std::pow(base,positions.size());
}

//Find index from board values given tuple pattern
int nTuplePattern::Encode(const std::array<int, 16>& _boardValues)
{
	int k = positions.size();

	int index = 0;

	for (int i = 0; i < k; i++)
	{
		int tileValue = _boardValues[positions[i]];
		index = index * base + tileValue;
	}

	return index;
}

int nTuplePattern::lutSize()
{
	return tableSize;
}

const std::vector<int>& nTuplePattern::GetPositions() const {
	return positions;
}

int nTuplePattern::GetBase() const {
	return base;
}


