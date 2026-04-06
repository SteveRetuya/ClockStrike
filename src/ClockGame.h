#ifndef CLOCK_GAME_H
#define CLOCK_GAME_H

#include "raylib.h"
#include <string>
#include <vector>

enum GameState
{
    MENU,
    TUTORIAL,
    DIFFICULTY_SELECT,
    NAME_INPUT,
    GAME,
    LEADERBOARD
};
enum Difficulty
{
    EASY,
    MEDIUM,
    HARD
};

class ClockGame
{
private:
    GameState currentState;
    std::string playerName;
    std::string userInput;
    int score;

    int targetHour, targetMinute;
    Difficulty currentDiff;
    float timeRemaining;
    Vector2 center;
    float radius;

    bool showResult;
    bool isCorrect;
    bool isGameOver;

    struct PlayerScore
    {
        std::string name;
        int score;
    };

    // Private helper methods
    void ResetRound(bool fullReset);
    void SaveToLeaderboard();
    void SetDifficulty(Difficulty d);

public:
    ClockGame();
    void Update();
    void Draw();
};

#endif