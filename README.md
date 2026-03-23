# 2048 AI using n-Tuple Networks and TD(λ)

This project implements a high-performance AI for the game 2048 using n-tuple networks and temporal-difference learning.

The system combines classical reinforcement learning techniques with efficient function approximation, achieving strong performance through reward design and training strategies.

## Demo

<p align="center">
  <img src="2048_GIF.gif" width="500"/>
</p>

## Overview

The agent learns to play 2048 through self-play using:

* n-tuple networks as a value function approximator
* Temporal Difference learning with eligibility traces (TD(λ))
* Experience replay for improved sample efficiency
* Dual value streams for modelling positive and negative outcomes

## Key Features

* TD(λ) learning with eligibility traces
* Experience replay buffer
* Symmetry-based state augmentation
* Custom reward shaping strategy
* Multi-thread friendly weight updates
* Real-time playable and visualisable 2048 environment

## Architecture

The system is composed of three main components:

### Agent

Selects actions using an epsilon-greedy policy based on the value function.

### Trainer

Handles learning using TD updates and manages experience replay.

### n-Tuple Network

Encodes board states into lookup tables using predefined patterns, allowing fast and scalable evaluation.

## How It Works

The board is encoded as a 1D feature array using log2 tile values.

Each move is evaluated using multiple n-tuple patterns, which map board configurations to learned weights.

The agent updates its value estimates using TD(λ), allowing it to learn from both immediate and delayed rewards.

## Reward Design

The reward function is split into two streams:

* Positive rewards:

  * Tile merges
  * Survival time
  * Keeping high-value tiles in optimal positions

* Negative rewards:

  * Loss of empty space
  * Disruption of board structure
  * Terminal states

This dual-stream approach improves stability and learning performance.

## Running the Project

Build the project using your preferred C++ compiler.

Run training:

```bash
./2048_ai
```

To visualise the agent, use the built-in game interface.

## Results

The agent is capable of consistently reaching high tile values (e.g. 512+ and beyond depending on training time and parameters).

Performance improves significantly with longer training (30k+ episodes).

## Technologies

* C++
* Raylib (for visualisation)
* Custom reinforcement learning framework

## Future Improvements

* Deeper training (100k+ episodes)
* Improved pattern generation
* Parallel training optimisation
* Alternative value function approximators
