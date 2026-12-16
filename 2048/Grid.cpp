#include "Grid.h"
#include <functional>
#include <string>
#include <array>

 // std::function

Grid::Grid()
{
	tiles = std::vector<std::vector<Tile>>(4);
	for (int r = 0; r < gridSize; ++r) {
		tiles[r].resize(gridSize);
	}

    //Find two random positions and set them to the value of 2 or 4 randomly
	int x1 = std::rand() % 4;
	int y1 = std::rand() % 4;

	int x2, y2;


	do {
		x2 = std::rand() % 4;
		y2 = std::rand() % 4;
	} while (x1 == x2 && y1 == y2);

	tiles[x1][y1] = (std::rand() % 10 == 0) ? 4 : 2;
	tiles[x2][y2] = (std::rand() % 10 == 0) ? 4 : 2;
}

void Grid::Reset()
{
    score = 0;
    tiles.assign(gridSize, std::vector<Tile>(gridSize));
    SpawnRandomTile();
    SpawnRandomTile();
}

void Grid::Draw(int x, int y, int size, const Font& font)
{
    const int margin = 12;
    const int totalMargin = (gridSize + 1) * margin;
    const int cellSize = (size - totalMargin) / gridSize;
    const float baseFontSize = cellSize / 2.0f;
    const float textSpacing = 1.0f;

    //Draw board background
    Rectangle boardRect = {
        (float)x,
        (float)y,
        (float)size,
        (float)size
    };

    DrawRectangleRounded(boardRect, 0.025f, 8, BOARD_BACKGROUND_COLOUR);

    //Draw each tile
    for (int r = 0; r < gridSize; ++r)
    {
        for (int c = 0; c < gridSize; ++c)
        {
            int tileX = x + margin + c * (cellSize + margin);
            int tileY = y + margin + r * (cellSize + margin);

            int value = tiles[r][c].getValue();
            Color tileColour = GRID_BACKGROUND_COLOUR;

            //Find tile colour
            if (value != 0)
                tileColour = tiles[r][c].getTileColor();

            Rectangle tileRect = {
                (float)tileX,
                (float)tileY,
                (float)cellSize,
                (float)cellSize
            };

            DrawRectangleRounded(tileRect, 0.06f, 8, tileColour);

            //Skip text for empty tiles
            if (value == 0)
                continue;

            //Measure tile number
            std::string valueString = std::to_string(value);
            float fontSize = baseFontSize;

            Vector2 textSize = MeasureTextEx(
                font, valueString.c_str(), fontSize, textSpacing);

            //Reduce font size if the number is too wide
            const float maxTextWidth = cellSize - margin * 2.0f;

            if (textSize.x > maxTextWidth)
            {
                fontSize *= maxTextWidth / textSize.x;

                textSize = MeasureTextEx(
                    font, valueString.c_str(), fontSize, textSpacing);
            }

            //Centre text within tile
            Vector2 textPosition = {
                tileX + (cellSize - textSize.x) / 2.0f,
                tileY + (cellSize - textSize.y) / 2.0f
            };

            DrawTextEx(font, valueString.c_str(), textPosition,
                fontSize, textSpacing, FONT_COLOUR);
        }
    }
}

bool Grid::CanMove()
{
    //If any cell is empty, we can move
    for (int row = 0; row < gridSize; ++row) {
        for (int col = 0; col < gridSize; ++col) {
            if (tiles[row][col].getValue() == 0) {
                return true;
            }
        }
    }

    //Check for horizontal merges
    for (int row = 0; row < gridSize; ++row) {
        for (int col = 0; col < gridSize - 1; ++col) {
            int value1 = tiles[row][col].getValue();
            int value2 = tiles[row][col + 1].getValue();
            if (value1 != 0 && value1 == value2) {
                return true;
            }
        }
    }

    //Check for vertical merges
    for (int col = 0; col < gridSize; ++col) {
        for (int row = 0; row < gridSize - 1; ++row) {
            int value1 = tiles[row][col].getValue();
            int value2 = tiles[row + 1][col].getValue();
            if (value1 != 0 && value1 == value2) {
                return true;
            }
        }
    }
    return false;
}


int Grid::GetScore()
{
    return score;
}

int Grid::CountEmpty()
{
    int emptyTiles = 0;


    for (int r = 0; r < gridSize; ++r) {
        for (int c = 0; c < gridSize; ++c) {
            if (IsCellEmpty(r, c))
                emptyTiles++;
        }
    }
    return emptyTiles;
}

bool Grid::SpawnRandomTile()
{
    //Find all tiles which are empty
	std::vector<std::pair<int,int>> emptyTiles;

	for (int r = 0; r < gridSize; ++r) {
		for (int c = 0; c < gridSize; ++c) {
			if (IsCellEmpty(r, c))
				emptyTiles.emplace_back(r,c);
		}
	}

    //If the list is empty, there is no space for a new tile
	if (emptyTiles.size() == 0)
		return false;

	int randomEmptyIndex = std::rand() % emptyTiles.size();

    //Find value of tile, 1/10 for it to be a 4, otherwise its a 2
	int val = (std::rand() % 10 == 0) ? 4 : 2;

	tiles[emptyTiles[randomEmptyIndex].first][emptyTiles[randomEmptyIndex].second] = Tile(val);

	return true;
}

bool Grid::IsCellEmpty(int _r, int _c)
{
    return tiles[_r][_c].getValue() == 0;
}

int Grid::GetTileValue(int _r, int _c)
{
    return tiles[_r][_c].getValue();
}

void Grid::AfterMove(bool moved)
{
    if (!moved) return;
    SpawnRandomTile();
}

void Grid::print()
{
    for (int row = 0; row < gridSize; row++)
    {
        for (int col = 0; col < gridSize; col++)
        {
            std::cout << tiles[row][col].getValue() << " ";
        }
        std::cout << std::endl;
    }
}

int Grid::GetHighestTile()
{
    int highscore = 0;
    for (int row = 0; row < gridSize; row++)
    {
        for (int col = 0; col < gridSize; col++)
        {
            if (tiles[row][col].getValue() != 0)
                highscore = std::max(highscore, tiles[row][col].getValue());
        }
    }

    return highscore;
}

std::vector<std::vector<Tile>> Grid::GetGrid()
{
    return tiles;
}

std::array<int, 16> Grid::GetFeatureArray()
{
    //Grid is proccessed by the tuple network as a 1D int array, with log2 tile values
    //This function processes the 2D array of Tile objects into that type
    std::array<int, 16> rtn{};
    int index = 0;

    for (int row = 0; row < gridSize; ++row)
    {
        for (int col = 0; col < gridSize; ++col)
        {
            Tile& tile = tiles[row][col];

            if (tile.getValue() == 0)
            {
                rtn[index] = 0;
            }
            else
            {
                int tileVal = tile.getValue();
                int codeVal = 0;

                while (tileVal > 1)
                {
                    tileVal /= 2;
                    ++codeVal;
                }
                rtn[index] = codeVal;
            }
            ++index;
        }
    }
    return rtn;
}

static bool SlideAndMergeLine(std::array<Tile*, 4> cells, int& score)
{
    //Single function to merge a row of tiles
    //Function is able to be used no matter the action, the input just needs arranging
    int scratch[4] = { 0,0,0,0 };
    int writeIdx = 0;
    for (int i = 0; i < 4; ++i) {
        int v = cells[i]->getValue();
        if (v != 0) scratch[writeIdx++] = v;
    }

    bool moved = (writeIdx < 4);

    for (int i = 0; i + 1 < writeIdx; ++i) {
        if (scratch[i] == scratch[i + 1]) {
            scratch[i] *= 2;
            score += scratch[i];
            scratch[i + 1] = 0;
            moved = true;
            ++i;
        }
    }

    int finalArr[4] = { 0,0,0,0 };
    int writeIdx2 = 0;
    for (int i = 0; i < 4; ++i) {
        if (scratch[i] != 0) {
            finalArr[writeIdx2++] = scratch[i];
        }
    }

    for (int i = 0; i < 4; ++i) {
        if (cells[i]->getValue() != finalArr[i]) {
            moved = true;
        }
        cells[i]->setValue(finalArr[i]);
    }

    return moved;
}



bool Grid::Move(Direction dir, bool spawnAfter)
{
    //Handle an action being taken
    //Effectively just processes the grid into 4 arrays to be merged individually
    bool anyMoved = false;

    switch (dir)
    {
    case Direction::Left:
        for (int r = 0; r < gridSize; ++r)
        {
            std::array<Tile*, 4> line;
            for (int c = 0; c < gridSize; ++c)
                line[c] = &tiles[r][c];
            anyMoved |= SlideAndMergeLine(line, score);
        }
        break;

    case Direction::Right:
        for (int r = 0; r < gridSize; ++r)
        {
            std::array<Tile*, 4> line;
            for (int c = 0; c < gridSize; ++c)
                line[c] = &tiles[r][gridSize - 1 - c];
            anyMoved |= SlideAndMergeLine(line, score);
        }
        break;

    case Direction::Up:
        for (int c = 0; c < gridSize; ++c)
        {
            std::array<Tile*, 4> line;
            for (int r = 0; r < gridSize; ++r)
                line[r] = &tiles[r][c];
            anyMoved |= SlideAndMergeLine(line, score);
        }
        break;

    case Direction::Down:
        for (int c = 0; c < gridSize; ++c)
        {
            std::array<Tile*, 4> line;
            for (int r = 0; r < gridSize; ++r)
                line[r] = &tiles[gridSize - 1 - r][c];
            anyMoved |= SlideAndMergeLine(line, score);
        }
        break;
    }

    if (spawnAfter)
        AfterMove(anyMoved);
    return anyMoved;
}

