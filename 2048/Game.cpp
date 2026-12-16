#include "Game.h"


void Game::Run()
{
	bool loop = true;

	while (!WindowShouldClose())
	{
		//Handle inputs
        if (IsKeyPressed(KEY_LEFT))
            Move(Direction::Left);

        else if (IsKeyPressed(KEY_RIGHT))
            Move(Direction::Right);

        else if (IsKeyPressed(KEY_UP))
            Move(Direction::Up);

        else if (IsKeyPressed(KEY_DOWN))
            Move(Direction::Down);

		Draw();
	}

	Close();
}

void Game::Draw()
{
    const int boardSize = WINDOW_SIZE_Y - BOARD_MARGIN * 2;
    const int hudX = boardSize + BOARD_MARGIN * 2;

    BeginDrawing();

    ClearBackground(BACKGROUND_COLOUR);

    grid.Draw(BOARD_MARGIN, BOARD_MARGIN, boardSize, boldFont);
    DrawHUD(hudX, BOARD_MARGIN);

    EndDrawing();
}


Game::Game(Agent& ai)
    : agent(ai)
{
    InitWindow(WINDOW_SIZE_X, WINDOW_SIZE_Y, "2048");
    LoadFonts();
    SetTargetFPS(FPS);
    std::srand(std::time(nullptr));
}

void Game::RunAuto(double initialDelayMs, unsigned int initialSeed)
{

    double delayMs = initialDelayMs;
    const double minDelayMs = 1.0;
    const double maxDelayMs = 1000.0;
    const double delayChangePerSecond = 600.0;
    bool isPaused = true;

    double accumulatorMs = 0.0;
    const int maxStepsPerFrame = 256;

    const double restartDelayMs = 2000.0;
    double gameOverElapsedMs = 0.0;

    unsigned int seed = initialSeed;

    std::srand(seed);
    grid.Reset();


    while (!WindowShouldClose())
    {
        float deltaTimeSec = GetFrameTime();

        //Handle pause
        if (IsKeyPressed(KEY_SPACE))
            isPaused = !isPaused;

        //Handle playback speed
        double speedMultiplier =
            (IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT))
            ? 3.0 : 1.0;

        if (IsKeyDown(KEY_RIGHT))
            delayMs -= delayChangePerSecond * deltaTimeSec * speedMultiplier;

        if (IsKeyDown(KEY_LEFT))
            delayMs += delayChangePerSecond * deltaTimeSec * speedMultiplier;

        if (delayMs < minDelayMs)
            delayMs = minDelayMs;

        if (delayMs > maxDelayMs)
            delayMs = maxDelayMs;

        //Delay restarting a completed game
        if (!grid.CanMove())
        {
            if (!isPaused)
                gameOverElapsedMs += deltaTimeSec * 1000;

            if (gameOverElapsedMs >= restartDelayMs)
            {
                //Log completed game
                std::cout << "Seed: " << seed
                    << " | Score: " << grid.GetScore()
                    << " | Highest tile: " << grid.GetHighestTile()
                    << " | Moves: " << moveCount << std::endl;

                //Start next game with a new seed
                seed++;
                std::srand(seed);
                grid.Reset();

                moveCount = 0;
                gameNumber++;

                gameOverElapsedMs = 0.0;
                accumulatorMs = 0.0;
            }

            Draw();
            continue;
        }

        //Only accumulate time whilst unpaused
        if (!isPaused)
            accumulatorMs += deltaTimeSec * 1000.0;

        //Step the simulation at the configured delay
        int stepsThisFrame = 0;
        double effectiveDelayMs = delayMs;

        while (!isPaused && grid.CanMove() &&
            accumulatorMs >= effectiveDelayMs &&
            stepsThisFrame < maxStepsPerFrame)
        {
            //Build successor features
            std::array<std::array<int, 16>, 4> successors;
            std::array<bool, 4> legality = { false, false, false, false };

            for (int directionIndex = 0; directionIndex < 4; ++directionIndex)
            {
                Grid gridCopy = grid;

                legality[directionIndex] = gridCopy.Move(
                    static_cast<Direction>(directionIndex), false);

                successors[directionIndex] = gridCopy.GetFeatureArray();
            }

            //Choose action greedily and apply it
            int bestDirection = agent.evaluateStateEpsilonGreedy(
                successors, legality, 0.0, 1.0, 0.001);

            Move(static_cast<Direction>(bestDirection));

            accumulatorMs -= effectiveDelayMs;
            stepsThisFrame += 1;
        }

        //Draw every frame so UI stays responsive even when paused
        Draw();
    }

    Close();
}



void Game::Move(Direction direction)
{
    if (grid.Move(direction, true))
        moveCount++;
}


void Game::DrawHUD(int x, int y)
{
    const int hudWidth = WINDOW_SIZE_X - x - BOARD_MARGIN;
    const int dividerEnd = x + hudWidth;
    const int secondColumn = x + hudWidth / 2;
    const float textSpacing = 1.0f;

    //Score
    DrawTextEx(regularFont, "Score",
        { (float)x, (float)y + 30 },
        30, textSpacing, HUD_LABEL_COLOUR);

    DrawTextEx(boldFont, TextFormat("%i", grid.GetScore()),
        { (float)x, (float)y + 80 },
        88, textSpacing, HUD_TEXT_COLOUR);

    //Highest tile
    DrawTextEx(regularFont, "Highest tile",
        { (float)x, (float)y + 245 },
        30, textSpacing, HUD_LABEL_COLOUR);

    DrawTextEx(boldFont, TextFormat("%i", grid.GetHighestTile()),
        { (float)x, (float)y + 295 },
        72, textSpacing, HUD_TEXT_COLOUR);

    //Move count
    DrawTextEx(regularFont, "Moves",
        { (float)x, (float)y + 440 },
        30, textSpacing, HUD_LABEL_COLOUR);

    DrawTextEx(boldFont, TextFormat("%i", moveCount),
        { (float)x, (float)y + 490 },
        64, textSpacing, HUD_TEXT_COLOUR);

    //Game number
    DrawTextEx(regularFont, "Game",
        { (float)secondColumn, (float)y + 440 },
        30, textSpacing, HUD_LABEL_COLOUR);

    DrawTextEx(boldFont, TextFormat("%i", gameNumber),
        { (float)secondColumn, (float)y + 490 },
        64, textSpacing, HUD_TEXT_COLOUR);
}

void Game::LoadFonts()
{
    regularFont = LoadFontEx("Fonts/Inter-Regular.ttf", 48, nullptr, 0);
    boldFont = LoadFontEx("Fonts/Inter-Bold.ttf", 96, nullptr, 0);

    SetTextureFilter(regularFont.texture, TEXTURE_FILTER_BILINEAR);
    SetTextureFilter(boldFont.texture, TEXTURE_FILTER_BILINEAR);
}

void Game::Close()
{
    UnloadFont(regularFont);
    UnloadFont(boldFont);

    CloseWindow();
}