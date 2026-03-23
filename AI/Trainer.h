#pragma once
#include "Agent.h"
#include "..\2048\Grid.h"
#include "ExpierenceReplay.h"

struct Trainer
{
public:
	Trainer(nTupleSet& _nSet, double _alphaPos, double _alphaNeg, double _gammaPos, double _gammaNeg);


	int PlayEpisode(double _epsilon, double lambda, double _A, double _B, bool useReplay = true);

	std::pair<double, double> GatherReward(Grid _state, Grid _nextState);

	std::vector<double> Evaluate(int evalGames, double _A, double _B);

	void SetLearningRates(double _alphaPos, double _alphaNeg);

private:
	ExperienceReplayBuffer replayBuffer;
	nTupleSet& nSet;
	Agent agent;
	double alphaPos;
	double alphaNeg;
	double gammaPos;
	double gammaNeg;
};