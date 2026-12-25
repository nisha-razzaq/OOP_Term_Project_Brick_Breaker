#include "GameEngine.h"
#include "ConsoleUI.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <conio.h>

using namespace std;

GameEngine::GameEngine()
    : paddle(24, BOTTOM_WALL - 2, 8, LEFT_WALL + 1, RIGHT_WALL),
      ball(28, BOTTOM_WALL - 3),
      score(0), highScore(0), lives(3), level(1), running(true) {
    loadHighScore();
}

GameEngine::~GameEngine() {
    for (Brick* b : bricks) delete b;
}

void GameEngine::loadHighScore() {
    ifstream file("brick_highscore.txt");
    if (file.is_open()) {
        file >> highScore;
        file.close();
    }
}

void GameEngine::saveHighScore() {
    if (score > highScore) {
        highScore = score;
        ofstream file("brick_highscore.txt");
        if (file.is_open()) {
            file << highScore;
            file.close();
        }
    }
}

void GameEngine::showTitleScreen() {
    system("cls");
    ConsoleUI::setColor(CYAN);
    cout << "\n\n";
    cout << "   ____  ____  ___ ____ _  __   ____  ____  _____    _    _  _______ ____  \n";
    cout << "  | __ )|  _ \\|_ _/ ___| |/ /  | __ )|  _ \\| ____|  / \\  | |/ / ____|  _ \\ \n";
    cout << "  |  _ \\| |_) || | |   | ' /   |  _ \\| |_) |  _|   / _ \\ | ' /|  _| | |_) |\n";
    cout << "  | |_) |  _ < | | |___| . \\   | |_) |  _ <| |___ / ___ \\| . \\| |___|  _ < \n";
    cout << "  |____/|_| \\_\\___\\____|_|\\_\\  |____/|_| \\_\\_____/_/   \\_\\_|\\_\\_____|_| \\_\\\n\n";

    ConsoleUI::setColor(YELLOW);
    cout << "                        C++ OOP SEMESTER PROJECT\n\n";
    ConsoleUI::setColor(WHITE);
    cout << "                    High Score: " << highScore << "\n\n";
    ConsoleUI::setColor(GREEN);
    cout << "                 Press ANY KEY to Start Game...";
    _getch();
}

void GameEngine::drawBorders() const {
    ConsoleUI::setColor(BLUE);
    for (int x = LEFT_WALL; x <= RIGHT_WALL; x++) {
        ConsoleUI::gotoXY(x, TOP_WALL);    cout << char(205);
        ConsoleUI::gotoXY(x, BOTTOM_WALL); cout << char(205);
    }
    for (int y = TOP_WALL; y <= BOTTOM_WALL; y++) {
        ConsoleUI::gotoXY(LEFT_WALL, y);  cout << char(186);
        ConsoleUI::gotoXY(RIGHT_WALL, y); cout << char(186);
    }
    ConsoleUI::gotoXY(LEFT_WALL, TOP_WALL);     cout << char(201);
    ConsoleUI::gotoXY(RIGHT_WALL, TOP_WALL);    cout << char(187);
    ConsoleUI::gotoXY(LEFT_WALL, BOTTOM_WALL);  cout << char(200);
    ConsoleUI::gotoXY(RIGHT_WALL, BOTTOM_WALL); cout << char(188);

    // Side Legend
    ConsoleUI::setColor(YELLOW);
    ConsoleUI::gotoXY(58, 4);  cout << "=== CONTROLS ===";
    ConsoleUI::setColor(WHITE);
    ConsoleUI::gotoXY(58, 6);  cout << "A / Left  : Move Left";
    ConsoleUI::gotoXY(58, 7);  cout << "D / Right : Move Right";
    ConsoleUI::gotoXY(58, 8);  cout << "ESC       : Quit Game";

    ConsoleUI::setColor(YELLOW);
    ConsoleUI::gotoXY(58, 11); cout << "=== BRICKS ===";
    ConsoleUI::setColor(RED);
    ConsoleUI::gotoXY(58, 13); cout << char(219) << char(219) << " Armor (2 Hits - 30pts)";
    ConsoleUI::setColor(GREEN);
    ConsoleUI::gotoXY(58, 14); cout << char(219) << char(219) << " Normal (1 Hit - 10pts)";

    ConsoleUI::setColor(YELLOW);
    ConsoleUI::gotoXY(58, 17); cout << "=== POWER-UPS ===";
    ConsoleUI::setColor(GREEN);
    ConsoleUI::gotoXY(58, 19); cout << "[W] Expand Paddle";
    ConsoleUI::setColor(CYAN);
    ConsoleUI::gotoXY(58, 20); cout << "[L] Extra Life";
}

void GameEngine::drawHUD() const {
    ConsoleUI::gotoXY(2, 1);
    ConsoleUI::setColor(WHITE);
    cout << "SCORE: ";
    ConsoleUI::setColor(YELLOW);
    cout << score << "   ";

    ConsoleUI::setColor(WHITE);
    cout << "HI-SCORE: ";
    ConsoleUI::setColor(CYAN);
    cout << highScore << "   ";

    ConsoleUI::setColor(WHITE);
    cout << "LEVEL: " << level << "   ";

    ConsoleUI::setColor(WHITE);
    cout << "LIVES: ";
    ConsoleUI::setColor(RED);
    for (int i = 0; i < 5; i++) {
        cout << (i < lives ? '*' : ' ');
    }
}

void GameEngine::setupLevel() {
    for (Brick* b : bricks) delete b;
    bricks.clear();
    powerUps.clear();

    int rowColors[4] = { RED, YELLOW, GREEN, CYAN };
    int brickWidth = 5;

    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 8; c++) {
            int bx = LEFT_WALL + 3 + c * (brickWidth + 1);
            int by = TOP_WALL + 2 + r;

            if (r == 0)
                bricks.push_back(new ReinforcedBrick(bx, by, brickWidth));
            else
                bricks.push_back(new NormalBrick(bx, by, brickWidth, rowColors[r - 1]));
        }
    }
    for (Brick* b : bricks) b->draw();
}

void GameEngine::checkCollisions() {
    int bx = ball.getX();
    int by = ball.getY();

    // Side & Top Walls
    if (bx <= LEFT_WALL + 1 || bx >= RIGHT_WALL - 1) {
        ball.bounceX();
        ConsoleUI::playSound(400, 15);
    }
    if (by <= TOP_WALL + 1) {
        ball.bounceY();
        ConsoleUI::playSound(400, 15);
    }

    // Paddle Bounce
    if (by == paddle.getY() - 1 && bx >= paddle.getX() && bx <= paddle.getX() + paddle.getWidth()) {
        int newDX = (bx < paddle.getX() + paddle.getWidth() / 2) ? -1 : 1;
        ball.setDirection(newDX, -1);
        ConsoleUI::playSound(520, 20);
    }

    // Bottom Pit
    if (by >= BOTTOM_WALL - 1) {
        lives--;
        paddle.resetWidth();
        ConsoleUI::playSound(200, 200);
        if (lives <= 0) running = false;
        else ball.reset(paddle.getX() + paddle.getWidth() / 2, paddle.getY() - 1);
    }

    // Brick Collisions 
    for (Brick* b : bricks) {
        if (b->isActive() && by == b->getY() && bx >= b->getX() && bx < b->getX() + b->getWidth()) {
            ball.bounceY();
            if (b->takeHit()) {
                score += b->getPoints();
                ConsoleUI::playSound(750, 20);
                if (rand() % 100 < 25) {
                    char pType = (rand() % 2 == 0) ? 'W' : 'L';
                    powerUps.push_back(PowerUp(b->getX() + 1, b->getY() + 1, pType));
                }
            } else {
                ConsoleUI::playSound(600, 20);
            }
            break;
        }
    }
}

void GameEngine::updatePowerUps() {
    for (int i = (int)powerUps.size() - 1; i >= 0; i--) {
        powerUps[i].fall(BOTTOM_WALL);

        if (powerUps[i].isActive() &&
            powerUps[i].getY() == paddle.getY() &&
            powerUps[i].getX() >= paddle.getX() - 2 &&
            powerUps[i].getX() <= paddle.getX() + paddle.getWidth()) {

            ConsoleUI::playSound(950, 40);
            if (powerUps[i].getType() == 'W') paddle.expand();
            else if (powerUps[i].getType() == 'L' && lives < 5) lives++;

            score += 50;
            powerUps[i].erase();
            powerUps[i].setActive(false);
        }

        if (!powerUps[i].isActive()) {
            powerUps.erase(powerUps.begin() + i);
        }
    }
}

bool GameEngine::isLevelCleared() const {
    for (Brick* b : bricks) {
        if (b->isActive()) return false;
    }
    return true;
}

void GameEngine::run() {
    ConsoleUI::hideCursor();
    showTitleScreen();

    system("cls");
    drawBorders();
    setupLevel();

    int ballTick = 0;

    while (running) {
        if (_kbhit()) {
            char key = _getch();
            if (key == 27) break;
            if (key == 'a' || key == 'A' || key == 75) paddle.moveLeft();
            if (key == 'd' || key == 'D' || key == 77) paddle.moveRight();
        }

        if (++ballTick >= 2) {
            ballTick = 0;
            ball.move();
            checkCollisions();
        }

        updatePowerUps();

        if (isLevelCleared()) {
            level++;
            score += 250;
            ball.reset(paddle.getX() + paddle.getWidth() / 2, paddle.getY() - 1);
            setupLevel();
        }

        drawHUD();
        paddle.draw();
        ball.draw();
        for (const PowerUp& p : powerUps) p.draw();

        Sleep(35);
    }

    saveHighScore();
    system("cls");
    ConsoleUI::setColor(RED);
    ConsoleUI::gotoXY(22, 8);  cout << "=== GAME OVER ===";
    ConsoleUI::setColor(WHITE);
    ConsoleUI::gotoXY(20, 10); cout << "Final Score : " << score;
    ConsoleUI::gotoXY(20, 11); cout << "High Score  : " << highScore;
    ConsoleUI::gotoXY(18, 14); system("pause");
}
