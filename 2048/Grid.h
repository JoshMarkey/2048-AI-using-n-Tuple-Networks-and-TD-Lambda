#pragma once
#include <vector>
#include "Tile.h"


enum class Direction {
	Left,
	Right,
	Up,
	Down
};

//Grid holds most of the game logic, doesnt hold any player interaction so is helpful as an interface for the AI

struct Grid
{
public:

	Grid();
	const int gridSize = 4;

	void Reset();

	void Draw(int x, int y, int size, const Font& font);

	bool CanMove();

	int GetScore();

	int CountEmpty();

	bool SpawnRandomTile();

	bool IsCellEmpty(int _r,int _c);

	int GetTileValue(int _r, int _c);

	bool Move(Direction dir, bool spawnAfter);

	void AfterMove(bool moved);

	void print();

	int GetHighestTile();

	std::vector<std::vector<Tile>> GetGrid();

	std::array<int, 16> GetFeatureArray();

	const Color GRID_BACKGROUND_COLOUR = { 57, 61, 68, 255 };
	const Color BOARD_BACKGROUND_COLOUR = { 44, 47, 53, 255 };
	const Color FONT_COLOUR = { 41, 39, 34, 255 };

private:

	int score = 0;

	std::vector<std::vector<Tile>> tiles;
};


