# 2048 AI Framework

This was my MSc dissertation project, in which I developed a reinforcement
learning framework from scratch in C++ to train an agent to play 2048.

The aim of the project was to explore a two-stream learning architecture,
allowing the agent to learn from rewards and punishments independently.

<p align="center">
    <img src="2048_GIF.gif" width="640"/>
</p>

## Implementation

I developed the entire system without external AI libraries, including
the game environment, learning algorithms and training system.

The agent uses temporal difference learning with eligibility traces (TD(λ)),
alongside an n-tuple network to approximate the value of board states.

The network uses 17 overlapping patterns of four tiles, covering rows,
columns and 2x2 squares. Each pattern has two lookup tables of 65,536
entries, one for each learning stream.

Other features I implemented include:

- Experience replay
- Rotational and reflective board symmetries
- Custom reward functions
- Multithreaded training using a shared network
- Saving and loading trained models
- Real-time visualisation using Raylib

## Results

As part of my research, I compared the performance of TD(0) and TD(λ).
Each configuration was trained five times for 25,000 games.

TD(λ) achieved a mean best evaluation score of 9,513, compared to 2,032
using TD(0), an improvement of approximately 4.7 times.

With further experimentation, my best-performing model achieved the
4096 tile after training for 40,000 games.

The model was then evaluated over 10,000 games, reaching the 1024 tile
or higher in 56.33% of games and the 2048 tile in 10.92%.

## Running the Demo

Download and extract the repository, then run `2048AI.exe` from the
`Build` folder. A trained model is included.

### Controls

- Space: Pause / Resume
- Left / Right Arrow: Change playback speed
- Shift + Arrow: Adjust speed more quickly

## Technologies

- C++17
- Raylib 5.0