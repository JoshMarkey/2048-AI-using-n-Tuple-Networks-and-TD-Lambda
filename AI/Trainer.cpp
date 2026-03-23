#include "Trainer.h"
#include <algorithm>
#include <cmath>

Trainer::Trainer(nTupleSet& _nSet, double _alphaPos, double _alphaNeg, double _gammaPos, double _gammaNeg)
    : nSet(_nSet), agent(_nSet), alphaPos(_alphaPos), alphaNeg(_alphaNeg),
    gammaPos(_gammaPos), gammaNeg(_gammaNeg), replayBuffer(10000)
{
}


int Trainer::PlayEpisode(double _epsilon, double _lambda, double _A, double _B, bool _useReplay)
{
    Grid state;
    nSet.ResetTraces();

    bool boostActivated = false;

    while (state.CanMove())
    {
        if (state.GetHighestTile() == 1024 && boostActivated)
        {
            boostActivated = true;
            _epsilon += 0.005;
        }
        else if (state.GetHighestTile() >= 4096)
        {
            std::cout << "========================================" << std::endl
                << "!!!!!4096!!!!!" << std::endl
                << "========================================" << std::endl;
        }

        std::array<int, 16> currentFeatures = state.GetFeatureArray();

        std::array<std::array<int, 16>, 4> succFeatures;
        std::array<bool, 4> legalMoves = { false,false,false,false };

        for (int i = 0; i < 4; ++i)
        {
            Grid copy = state;
            legalMoves[i] = copy.Move(static_cast<Direction>(i), false);
            succFeatures[i] = copy.GetFeatureArray();
        }

        int bestMove = agent.evaluateStateEpsilonGreedy(succFeatures, legalMoves, _epsilon, _A, _B);
        Direction action = static_cast<Direction>(bestMove);

        Grid prevState = state;
        state.Move(action, true);

        std::pair<double, double> reward = GatherReward(prevState, state);

        std::array<std::array<int, 16>, 4> nextSuccFeatures;
        std::array<bool, 4> nextLegalMoves = { false,false,false,false };

        for (int i = 0; i < 4; ++i)
        {
            Grid copy = state;
            nextLegalMoves[i] = copy.Move(static_cast<Direction>(i), false);
            nextSuccFeatures[i] = copy.GetFeatureArray();
        }

        double bestPosNext = -std::numeric_limits<double>::infinity();
        double bestNegNext = std::numeric_limits<double>::infinity();
        bool foundNext = false;

        for (int i = 0; i < 4; ++i)
        {
            if (!nextLegalMoves[i]) continue;
            foundNext = true;

            auto eval = nSet.Evaluate(nextSuccFeatures[i]);
            bestPosNext = std::max(bestPosNext, std::get<0>(eval));
            bestNegNext = std::min(bestNegNext, std::get<1>(eval));
        }

        if (!foundNext) {
            bestPosNext = 0.0;
            bestNegNext = 0.0;
        }

        //Store experience for replay
        if (_useReplay) {
            Experience exp;
            exp.stateFeatures = currentFeatures;
            exp.posReward = reward.first;
            exp.negReward = reward.second;
            exp.nextStateFeatures = state.GetFeatureArray();
            exp.terminal = !state.CanMove();
            replayBuffer.Add(exp);
        }

        //TD(l) update during episode
        double targetPos = reward.first + gammaPos * bestPosNext;
        double targetNeg = reward.second + gammaNeg * bestNegNext;

        auto currentEval = nSet.EvaluateSym(currentFeatures);
        double tdErrorPos = targetPos - currentEval.first;
        double tdErrorNeg = targetNeg - currentEval.second;

        nSet.UpdateSym(currentFeatures,
            tdErrorPos,
            tdErrorNeg,
            alphaPos,
            alphaNeg,
            gammaPos,
            gammaNeg,
            _lambda);
    }

    //Train from replay buffer at end of episode
    if (_useReplay && replayBuffer.CanSample(64)) {
        auto batch = replayBuffer.Sample(64);

        for (const auto& exp : batch)
        {
            auto nextEval = nSet.Evaluate(exp.nextStateFeatures);
            double valuePosNext = exp.terminal ? 0.0 : std::get<0>(nextEval);
            double valueNegNext = exp.terminal ? 0.0 : std::get<1>(nextEval);

            double targetPos = exp.posReward + gammaPos * valuePosNext;
            double targetNeg = exp.negReward + gammaNeg * valueNegNext;

            auto currentEval = nSet.Evaluate(exp.stateFeatures);
            double tdErrorPos = targetPos - std::get<0>(currentEval);
            double tdErrorNeg = targetNeg - std::get<1>(currentEval);

            nSet.UpdateSymTD0(exp.stateFeatures, tdErrorPos, tdErrorNeg, alphaPos, alphaNeg);
        }
    }


    return state.GetHighestTile();
}



std::pair<double, double> Trainer::GatherReward(Grid _state, Grid _nextState) 
{
    std::pair<double, double> reward{ 0.0, 0.0 };

    //Positive stream reward merges
    int scoreDelta = _nextState.GetScore() - _state.GetScore();
    if (scoreDelta > 0) reward.first += std::log2((3 * scoreDelta) + 1);

    //Reward just for surviving (encourages longer play)
    reward.first += 0.1; int highest = _nextState.GetHighestTile();

    //Encourage keeping highest tile in top-left corner
    if (_nextState.GetTileValue(0, 0) == highest)
    {
        reward.first += std::log2(highest) / 2.5;
    }

    //Penalty if top tile was displaced from corner
    if (_state.GetTileValue(0, 0) == highest && _nextState.GetTileValue(0, 0) != highest)
    {
        reward.second += 1.5;
    } 

    //Stacking bonus  reward if top tiles are in 2x2 corner
    std::vector<int> topTiles;
    for (int y = 0; y < 4; ++y)
        for (int x = 0; x < 4; ++x)
            topTiles.push_back(_nextState.GetTileValue(x, y));

    std::sort(topTiles.begin(), topTiles.end(), std::greater<int>());

    int top1 = topTiles[0], top2 = topTiles[1], top3 = topTiles[2];
    int cornerSum = 0;

    for (int y = 0; y < 2; ++y)
        for (int x = 0; x < 2; ++x)
            cornerSum += _nextState.GetTileValue(x, y);

    //Negative stream penalise space reduction only when no merge happened 
    int emptyBefore = _state.CountEmpty();
    int emptyAfter = _nextState.CountEmpty();
    int lost = emptyBefore - emptyAfter;
    if (scoreDelta == 0 && lost > 0)
        reward.second += 0.25 * lost;

    //Terminal state penalty
    if (!_nextState.CanMove()) reward.second += 7.5; // was 10.0

    //Clamp values to reasonable ranges 
    reward.first = std::clamp(reward.first, 0.0, 65.0);
    reward.second = std::clamp(reward.second, 0.0, 65.0);

    //Apply weight to negative reward
    reward.second *= 0.8;
    return reward;
}



std::vector<double> Trainer::Evaluate(int evalGames, double _A, double _B)
{
    // 5) Evaluate the learned policy over several games
    int highestTile = 0;
    int totalScore = 0;
    std::vector<int> scoreList;
    int bestScore = 0;
    std::vector < std::vector < Tile>> bestGrid;

    double newAccess = 0;

    for (int gameIndex = 0; gameIndex < evalGames; ++gameIndex) {
        Grid grid;
        while (grid.CanMove()) {
            std::array<std::array<int, 16>, 4> successorFeatures;
            std::array<bool, 4>               legalMoves{};

            for (int dirIndex = 0; dirIndex < 4; ++dirIndex) {
                Grid copy = grid;
                legalMoves[dirIndex] = copy.Move(static_cast<Direction>(dirIndex), false);
                successorFeatures[dirIndex] = copy.GetFeatureArray();
            }

            auto evalResults = agent.evaluateState(successorFeatures, legalMoves, _A, _B);

            int bestMove = std::get<0>(evalResults);
            newAccess += std::get<1>(evalResults);

            grid.Move(static_cast<Direction>(bestMove), true);
        }

        highestTile = std::max(highestTile, grid.GetHighestTile());
        int score = grid.GetScore();
        scoreList.push_back(score);
        if (score > bestScore)
        {
            bestGrid = grid.GetGrid();
            bestScore = score;
        }
        totalScore += score;
    }

    double averageScore = static_cast<double>(totalScore) / evalGames;
    std::sort(scoreList.begin(), scoreList.end());
    double median = scoreList[(int)(evalGames / 2)];

    double newAccessMean = newAccess / evalGames;


    if (evalGames != 1)
    {
        std::cout << std::endl << "Number of games tested: " << evalGames << std::endl;
        std::cout << "Mean score: " << averageScore << std::endl;

        std::cout << "Median score: " << median << std::endl;

        std::cout << "Highest Tile: " << highestTile << std::endl;
        std::cout << "Highest Score: " << bestScore << std::endl;
        std::cout << "New Access Mean: " << newAccessMean << std::endl << std::endl;


        for (int r = 0; r < 4; ++r) {
            for (int c = 0; c < 4; ++c) {
                std::cout << bestGrid[r][c].getValue() << "  ";
            }
            std::cout << std::endl;
        }
    }

    std::vector<double> results;

    results.push_back(averageScore);
    results.push_back(bestScore);
    results.push_back(highestTile);
    results.push_back(newAccessMean);
    
    return results;

}

void Trainer::SetLearningRates(double _alphaPos, double _alphaNeg)
{
    alphaNeg = _alphaNeg;
    alphaPos = _alphaPos;
}

