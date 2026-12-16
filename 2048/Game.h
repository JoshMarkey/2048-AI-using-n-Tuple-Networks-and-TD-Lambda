#pragma once
#define _CRT_SECURE_NO_WARNINGS


#include "Grid.h"
#include "..\AI/Agent.h"
#include <array>
#include <thread>
#include <chrono>


/*
Game class is for a user to play the game, rather than the AI
This was useful for testing and debugging the actual game
Was also used for visual analysis of the AI by injecting the moves

*/
struct Game 
{
public:
	//Poor design here
	//Commenting and uncommenting was used to swap between manual play and the AI agent
	//Game();
	Game(Agent& ai);
	
	//Main game loop entry - call this to play the game
	void Run();

	//Draw the grid
	void Draw();

	//Getter interfaces with the grid to create a 1D int array of values rather than 2D Tile array
	std::array<int, 16> GetFeatureArray() { return grid.GetFeatureArray(); }

	//Runs the AI with a set agent, delay between moves so that visual analysis can be done
	void RunAuto(double initialDelayMs = 200.0, unsigned int initialSeed = 0);

private:
	Grid grid;
	Agent& agent;
	//Pixel size of the window
	const int WINDOW_SIZE_X = 1280;
	const int WINDOW_SIZE_Y = 720;
	const int BOARD_MARGIN = 48;
	const int FPS = 60;

	//HUD stuff
	void DrawHUD(int x, int y);
	void Move(Direction direction);

	int moveCount = 0;
	int gameNumber = 1;
	bool autoMode = false;

	const Color BACKGROUND_COLOUR = { 24, 26, 30, 255 }; //#181A1E
	const Color HUD_TEXT_COLOUR = { 241, 243, 245, 255 }; //#F1F3F5
	const Color HUD_LABEL_COLOUR = { 174, 183, 195, 255 }; //#AEB7C3

	//Font importing
	Font regularFont;
	Font boldFont;

	void LoadFonts();
	void Close();

};