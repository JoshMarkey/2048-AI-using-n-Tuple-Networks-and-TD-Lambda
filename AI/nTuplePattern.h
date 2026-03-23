#pragma once
#include <vector>
#include <array>


struct nTuplePattern
{
	nTuplePattern(std::vector<int> _positions, int _base);

	int Encode(const std::array<int, 16>& _boardValues);

	int lutSize();

	int GetBase() const;

	const std::vector<int>& GetPositions() const;

private:
	
	std::vector<int> positions;
	int base;
	int tableSize;

};