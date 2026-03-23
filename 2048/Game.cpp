#include "Game.h"


void Game::Run()
{
	bool loop = true;

	while (!WindowShouldClose())
	{
		//Handle inputs
		if (IsKeyPressed(KEY_LEFT))
			grid.Move(Direction::Left, true);

		else if (IsKeyPressed(KEY_RIGHT))
			grid.Move(Direction::Right, true);

		else if (IsKeyPressed(KEY_UP)) 
			grid.Move(Direction::Up, true);

		else if (IsKeyPressed(KEY_DOWN)) 
			grid.Move(Direction::Down, true);

		Draw();
	}

	CloseWindow();
}

void Game::Draw()
{
	BeginDrawing();

	ClearBackground(grid.WINDOW_BACKGROUND_COLOUR);
	grid.Draw();

	EndDrawing();
}


Game::Game(Agent& ai)
    : agent(ai)
{
    InitWindow(WINDOW_SIZE_X, WINDOW_SIZE_Y, "2048");
    SetTargetFPS(FPS);
    std::srand(std::time(nullptr));
}

void Game::RunAuto(double initialDelayMs)
{
    //Make input responsive by polling every frame
    SetTargetFPS(144);

    double delayMs = initialDelayMs;
    const double minDelayMs = 1.0;
    const double maxDelayMs = 1000.0;
    const double delayChangePerSecond = 600.0;
    bool isPaused = false;

    double accumulatorMs = 0.0;
    const int maxStepsPerFrame = 256;

    while (!WindowShouldClose())
    {
        float deltaTimeSec = GetFrameTime();
        accumulatorMs += static_cast<double>(deltaTimeSec) * 1000.0;

        if (IsKeyPressed(KEY_SPACE)) {
            isPaused = !isPaused;
        }

        double speedMultiplier = (IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT)) ? 3.0 : 1.0;

        if (IsKeyDown(KEY_RIGHT)) {
            delayMs -= delayChangePerSecond * deltaTimeSec * speedMultiplier;
        }
        if (IsKeyDown(KEY_LEFT)) {
            delayMs += delayChangePerSecond * deltaTimeSec * speedMultiplier;
        }
        if (delayMs < minDelayMs) delayMs = minDelayMs;
        if (delayMs > maxDelayMs) delayMs = maxDelayMs;

        //Step the simulation at the configured delay
        int stepsThisFrame = 0;
        double effectiveDelayMs = delayMs;

        while (!isPaused && grid.CanMove() && accumulatorMs >= effectiveDelayMs && stepsThisFrame < maxStepsPerFrame)
        {
            //Build successor features
            std::array<std::array<int, 16>, 4> successors;
            std::array<bool, 4> legality = { false,false,false,false };

            for (int directionIndex = 0; directionIndex < 4; ++directionIndex) {
                Grid gridCopy = grid;
                legality[directionIndex] = gridCopy.Move(static_cast<Direction>(directionIndex), false);
                successors[directionIndex] = gridCopy.GetFeatureArray();
            }

            //Choose action greedily and apply it
            int bestDirection = agent.evaluateStateEpsilonGreedy(successors, legality, 0.0, 1.0, 0.001);
            grid.Move(static_cast<Direction>(bestDirection), true);

            accumulatorMs -= effectiveDelayMs;
            stepsThisFrame += 1;

            //Auto restart when the game ends
            if (!grid.CanMove()) {
                if (64 >= grid.GetHighestTile())
                    std::cout << "SMALL LOSS" << std::endl;
                grid.Reset();
                accumulatorMs = 0.0;
                break;
            }
        }

        //Draw every frame so UI stays responsive even when paused
        Draw();
    }

    CloseWindow();
}


