#include <iostream>
#include <fstream>
#include <vector>
#include <thread>
#include <mutex>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <atomic>
#include <numeric>

#include "2048/Grid.h"
#include "AI/nTupleSet.h"
#include "AI/Agent.h"
#include "AI/Trainer.h"
#include "AI/PatternGenerator.h"
#include "2048/Game.h"

int main()
{
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    bool foundWorkingSolution = false;

    while (!foundWorkingSolution) {
        foundWorkingSolution = true;

        //Configuration: best hyperparameters so far
        const int FeatureBase = 16;
        const int TrainingEpisodes = 45000;
        const int EvalGames = 200;
        const double AlphaPos = 1e-6;
        const double AlphaNeg = 0.0075;
        const double GammaPos = 0.966;
        const double GammaNeg = 0.85;
        const double WeightBound = 30.0;
        const double Lambda = 0.49;

        double A = 1;
        double B = 0.01;

        //Multithreading setup
        unsigned int numThreads = 3;
        const int episodesPerThread = TrainingEpisodes / numThreads;

        //epsilon
        double epsilonStart = 0.003;
        double epsilon = epsilonStart;
        double epsilonEnd = 0.001;

        //# Build shared n-tuple set and add patterns
        nTupleSet tupleSet;
        AddOptimalPatterns(tupleSet, FeatureBase);

        tupleSet.LoadFromFile("HighestScoreModel6");

        Agent agent(tupleSet);
        Game game(agent);
        game.RunAuto(100, static_cast<unsigned int>(std::time(nullptr)));
        return 0;

        //Prepare CSV for logging evaluation results
        std::ofstream resultsFile("TestResults.csv");
        resultsFile << "episode,meanScore,bestScore,highestTile,newAccessMean\n";
        std::mutex fileMutex;
        std::mutex epsilonMutex;
        std::atomic<int> totalEpisodeBudget{ TrainingEpisodes };

        std::atomic<int> globalEpisodeCounter{ 0 };

        //Spawn worker threads
        std::vector<std::thread> workers;
        workers.reserve(numThreads);

        bool boostEpisodes = false;

        double highestMean = 0;


        for (unsigned int t = 0; t < numThreads; ++t) {
            workers.emplace_back([&]() {
                Trainer trainer(tupleSet, AlphaPos, AlphaNeg, GammaPos, GammaNeg);

            while (true) {
                int totalEp = globalEpisodeCounter.fetch_add(1);
                if (totalEp >= totalEpisodeBudget.load()) break;

                //Play one episode with TD(lambda)
                trainer.PlayEpisode(epsilon, Lambda, A, B);
                {
                    std::lock_guard<std::mutex> lock(epsilonMutex);
                    double decayRate = (epsilonStart - epsilonEnd) / totalEpisodeBudget.load();
                    epsilon = std::max(epsilon - decayRate, epsilonEnd);
                }

                //Periodic weight rescale
                if (totalEp % 10 == 0) {
                    tupleSet.RescaleWeights(WeightBound);
                }

                //Evaluate and log every 100 global episodes
                if (totalEp % 100 == 0) {
                    std::cout << "Episode: " << totalEp << std::endl;
                    std::vector<double> results = trainer.Evaluate(EvalGames, A, B);

                    std::lock_guard<std::mutex> lock(fileMutex);
                    resultsFile << totalEp << "," << results[0] <<
                        "," << results[1] <<
                        "," << results[2] <<
                        "," << results[3] << "\n";
                    resultsFile.flush();

                    if (results[2] >= 2048)
                    {
                        if (highestMean < results[0])
                        {
                            highestMean = results[0];
                            tupleSet.SaveToFile("TrainedModel");
                            foundWorkingSolution = true;

                        }
                    }
                }


            }
                });
        }

        //# Join threads
        for (auto& worker : workers) {
            worker.join();
        }

        //Final evaluation on shared model
        {
            Trainer finalTrainer(tupleSet, AlphaPos, AlphaNeg, GammaPos, GammaNeg);
            finalTrainer.Evaluate(EvalGames, A, B);
        }

        tupleSet.SaveToFile("FinalResult");
        resultsFile.close();
    }

   //Launch automated play
   //Agent agent(tupleSet);
   //Game game(agent);
   //game.RunAuto(1500);


    return 0;
}
