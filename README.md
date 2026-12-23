# Enemy AI & Combat System

An AI-driven combat system developed using **Unreal Engine 5, C++, and Blueprints**, featuring enemy patrol, player detection, chasing, attack mechanics, and health management.

## About the Project

This project focuses on developing an interactive enemy AI system in Unreal Engine 5. The enemy uses AI behavior to patrol the environment, detect the player, pursue them, and initiate attacks when the player is within range.

The project demonstrates practical implementation of AI behavior, gameplay programming, and combat mechanics using Unreal Engine's C++ framework.

## Tech Stack

- **Game Engine:** Unreal Engine 5
- **Programming Language:** C++
- **Visual Scripting:** Blueprints
- **AI System:** Unreal Engine AI Framework
- **Version Control:** Git & GitHub

## Key Features

- **Enemy Patrol:** AI-controlled enemy patrols the environment.
- **Player Detection:** Detects the player using AI perception.
- **Enemy Chasing:** Enemy pursues the player after detection.
- **Combat System:** Enemy attacks the player when within attack range.
- **Health System:** Player and enemy health management.
- **Damage System:** Enemy attacks deal 10 damage per hit.
- **Enemy Health:** Enemy has 75 health points.
- **Game Over System:** Triggers the game-over state when player health reaches zero.

## Technical Implementation

- Implemented enemy AI behavior using Unreal Engine's AI framework.
- Developed player detection and enemy chasing functionality.
- Created attack and damage mechanics using C++.
- Implemented health management for player and enemy characters.
- Integrated gameplay logic to trigger the game-over state when player health reaches zero.

## Gameplay Flow

1. Enemy patrols the environment.
2. Enemy detects the player.
3. Enemy starts chasing the player.
4. Enemy attacks when the player enters attack range.
5. Player health decreases with each successful attack.
6. Game-over state triggers when player health reaches zero.

## Project Structure

```text
AIProject/
├── Config/
├── Content/
├── Source/
│   └── AIProject/
│       ├── AIProjectCharacter
│       ├── AIProjectGameMode
│       └── ...
├── AIProject.uproject
└── README.md
```

## Learning Outcomes

- Understanding Unreal Engine AI architecture.
- Implementing AI-controlled enemy behavior.
- Working with player detection and pursuit systems.
- Developing combat and damage systems using C++.
- Managing character health and gameplay states.
- Integrating AI behavior with gameplay mechanics.

## Future Improvements

- Implement Behavior Trees for advanced enemy decision-making.
- Add multiple enemy types with different attack patterns.
- Introduce advanced combat animations.
- Implement enemy difficulty scaling.
- Add more complex AI behaviors and navigation.

## Author

**Rushikesh Arabale**

- GitHub: [Rushi3222](https://github.com/Rushi3222)
