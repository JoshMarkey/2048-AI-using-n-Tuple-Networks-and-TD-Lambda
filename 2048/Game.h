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
	void RunAuto(double delayMs = 200.0);

private:
	Grid grid;
	Agent& agent;
	//Pixel size of the window
	const int WINDOW_SIZE_X = 800;
	const int WINDOW_SIZE_Y = 950;
	const int FPS = 60;

};