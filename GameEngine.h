#ifndef GAMEENGINE_H
#define GAMEENGINE_H

#include <vector>
#include "Entities.h"
#include "Bricks.h"

class GameEngine {
private:
    static const int LEFT_WALL = 2;
    static const int RIGHT_WALL = 54;
    static const int TOP_WALL = 3;
    static const int BOTTOM_WALL = 24;

    Paddle paddle;
    Ball ball;
    std::vector<Brick*> bricks;
    std::vector<PowerUp> powerUps;

    int score;
    int highScore;
    int lives;
    int level;
    bool running;

    void loadHighScore();
    void saveHighScore();
    void showTitleScreen();
    void drawBorders() const;
    void drawHUD() const;
    void setupLevel();
    void checkCollisions();
    void updatePowerUps();
    bool isLevelCleared() const;

public:
    GameEngine();
    ~GameEngine();
    void run();
};

#endif
