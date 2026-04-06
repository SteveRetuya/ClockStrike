#include "ClockGame.h"
#include <fstream>
#include <cmath>
#include <algorithm>

ClockGame::ClockGame()
{
    currentState = MENU;
    playerName = "";
    center = {400, 250};
    radius = 120;
    ResetRound(true);
}

void ClockGame::SetDifficulty(Difficulty d)
{
    currentDiff = d;
    // Set time limits based on choice
    if (d == EASY)
        timeRemaining = 45.0f;
    else if (d == MEDIUM)
        timeRemaining = 30.0f;
    else
        timeRemaining = 15.0f;
}

void ClockGame::ResetRound(bool fullReset)
{
    targetHour = GetRandomValue(1, 12);
    targetMinute = GetRandomValue(0, 59);
    userInput = "";
    showResult = false;
    isGameOver = false;
    timeRemaining = (currentDiff == EASY) ? 45.0f : (currentDiff == MEDIUM ? 30.0f : 15.0f);
    if (fullReset)
        score = 0;
}

void ClockGame::SaveToLeaderboard()
{
    std::ofstream outFile("leaderboard.txt", std::ios::app);
    if (outFile.is_open())
    {
        outFile << playerName << " " << score << "\n";
        outFile.close();
    }
}

void ClockGame::Update()
{
    if (currentState == MENU)
    {
        if (IsKeyPressed(KEY_ENTER))
            currentState = DIFFICULTY_SELECT;
        if (IsKeyPressed(KEY_L))
            currentState = LEADERBOARD;
        if (IsKeyPressed(KEY_T))
            currentState = TUTORIAL;
    }
    else if (currentState == DIFFICULTY_SELECT)
    {
        if (IsKeyPressed(KEY_ONE))
        {
            SetDifficulty(EASY);
            currentState = NAME_INPUT;
        }
        else if (IsKeyPressed(KEY_TWO))
        {
            SetDifficulty(MEDIUM);
            currentState = NAME_INPUT;
        }
        else if (IsKeyPressed(KEY_THREE))
        {
            SetDifficulty(HARD);
            currentState = NAME_INPUT;
        }
    }
    else if (currentState == NAME_INPUT)
    {
        int key = GetCharPressed();
        while (key > 0)
        {
            if (playerName.length() < 12)
                playerName += (char)key;
            key = GetCharPressed();
        }
        if (IsKeyPressed(KEY_BACKSPACE) && !playerName.empty())
            playerName.pop_back();
        if (IsKeyPressed(KEY_ENTER) && !playerName.empty())
            currentState = GAME;
    }
    else if (currentState == GAME)
    {
        if (!isGameOver && !showResult)
        {
            timeRemaining -= GetFrameTime();
            if (timeRemaining <= 0)
                isGameOver = true;

            int key = GetCharPressed();
            while (key > 0)
            {
                if (((key >= 48 && key <= 57) || key == 58) && userInput.length() < 5)
                    userInput += (char)key;
                key = GetCharPressed();
            }
            if (IsKeyPressed(KEY_BACKSPACE) && !userInput.empty())
                userInput.pop_back();

            if (IsKeyPressed(KEY_ENTER) && userInput.length() >= 3)
            {
                size_t colonPos = userInput.find(':');
                if (colonPos != std::string::npos)
                {
                    int h = std::stoi(userInput.substr(0, colonPos));
                    int m = std::stoi(userInput.substr(colonPos + 1));
                    isCorrect = (h == targetHour && m == targetMinute);
                    showResult = true;
                    if (isCorrect)
                        score += 100;
                    else
                        isGameOver = true;
                }
            }
        }
        else if (IsKeyPressed(KEY_R))
        {
            if (isGameOver)
            {
                SaveToLeaderboard();
                currentState = MENU;
                ResetRound(true);
            }
            else
            {
                ResetRound(false);
            }
        }
    }
    else if (currentState == LEADERBOARD)
    {
        if (IsKeyPressed(KEY_BACKSPACE) || IsKeyPressed(KEY_ESCAPE))
            currentState = MENU;
    }
    else if (currentState == TUTORIAL)
    {
        if (IsKeyPressed(KEY_ENTER))
            currentState = DIFFICULTY_SELECT;
        if (IsKeyPressed(KEY_BACKSPACE))
            currentState = MENU;
    }
}

void ClockGame::Draw()
{
    if (currentState == MENU)
    {
        DrawText("ClockStrike", 275, 150, 40, DARKBLUE);
        DrawText("Press [ENTER] to Start", 275, 250, 20, DARKGRAY);
        DrawText("Press [L] for Leaderboard", 275, 290, 20, GRAY);
        DrawText("Press [T] for Tutorial", 275, 330, 20, GRAY);
    }
    else if (currentState == NAME_INPUT)
    {
        DrawText("ENTER YOUR NAME:", 280, 180, 25, BLACK);
        DrawRectangleLines(280, 220, 240, 40, BLACK);
        DrawText(playerName.c_str(), 295, 230, 20, BLUE);
        DrawText("Press ENTER to confirm", 290, 280, 15, GRAY);
    }
    else if (currentState == GAME)
    {
        DrawText(TextFormat("Score: %04d", score), 650, 20, 25, DARKGREEN);
        DrawText(TextFormat("Time: %.1f", timeRemaining), 20, 20, 25, (timeRemaining < 5 ? RED : BLACK));
        DrawCircleLines(center.x, center.y, radius, BLACK);

        if (currentDiff == EASY)
        {
            for (int m = 0; m < 60; m++)
            {
                float angle = (m * 6 - 90) * (PI / 180.0f);
                float dotX = center.x + cos(angle) * (radius - 5);
                float dotY = center.y + sin(angle) * (radius - 5);
                if (m % 5 == 0)
                    DrawCircle(dotX, dotY, 3, DARKGRAY);
                else
                    DrawCircle(dotX, dotY, 1, LIGHTGRAY);
            }
        }
        if (currentDiff == EASY || currentDiff == MEDIUM)
        {
            for (int i = 1; i <= 12; i++)
            {
                float angle = (i * 30 - 90) * (PI / 180.0f);
                DrawText(std::to_string(i).c_str(), center.x + cos(angle) * (radius - 20) - 5, center.y + sin(angle) * (radius - 20) - 5, 20, DARKGRAY);
            }
        }

        float minAngle = (targetMinute * 6 - 90) * (PI / 180.0f);
        DrawLineEx(center, {center.x + cos(minAngle) * 100, center.y + sin(minAngle) * 100}, 3, RED);
        float hourAngle = (targetHour * 30 + targetMinute * 0.5f - 90) * (PI / 180.0f);
        DrawLineEx(center, {center.x + cos(hourAngle) * 60, center.y + sin(hourAngle) * 60}, 6, BLACK);

        DrawRectangleLines(350, 400, 100, 40, BLACK);
        DrawText(userInput.c_str(), 365, 410, 25, BLUE);

        if (isGameOver)
            DrawText("GAME OVER! Press [R]", 280, 500, 25, RED);
        else if (showResult)
            DrawText("CORRECT! Press [R]", 290, 500, 25, GREEN);
    }
    else if (currentState == LEADERBOARD)
    {
        DrawText("TOP SCORES", 320, 50, 30, BLACK);
        std::ifstream file("leaderboard.txt");
        std::vector<PlayerScore> scores;
        std::string n;
        int s;
        while (file >> n >> s)
            scores.push_back({n, s});
        file.close();

        std::sort(scores.begin(), scores.end(), [](const PlayerScore &a, const PlayerScore &b)
                  { return a.score > b.score; });

        int y = 100;
        int limit = (scores.size() > 10) ? 10 : scores.size();
        for (int i = 0; i < limit; i++)
        {
            DrawText(TextFormat("%d. %s", i + 1, scores[i].name.c_str()), 250, y, 20, DARKGRAY);
            DrawText(TextFormat("%d", scores[i].score), 500, y, 20, BLUE);
            y += 35;
        }
        DrawText("Press [BACKSPACE] to return", 260, 550, 18, GRAY);
    }
    else if (currentState == DIFFICULTY_SELECT)
    {
        DrawText("SELECT DIFFICULTY", 230, 150, 35, DARKGRAY);
        DrawText("[1] EASY   (Dots + Numbers)", 200, 250, 20, DARKGREEN);
        DrawText("[2] MEDIUM (Numbers Only)", 200, 300, 20, ORANGE);
        DrawText("[3] HARD   (Blank Face)", 200, 350, 20, RED);
    }
    else if (currentState == TUTORIAL)
    {
        DrawRectangle(150, 100, 500, 400, LIGHTGRAY);
        DrawText("HOW TO PLAY", 320, 130, 30, MAROON);
        DrawText("- Read the Analog Clock.", 180, 200, 20, BLACK);
        DrawText("- Type time as HH:MM.", 180, 240, 20, BLACK);
        DrawText("Press [ENTER] to Continue", 300, 440, 15, DARKGRAY);
    }
}