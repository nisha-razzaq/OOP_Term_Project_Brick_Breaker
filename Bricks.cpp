#include "Bricks.h"
#include "ConsoleUI.h"
#include <iostream>

using namespace std;

// --- BASE BRICK ---
Brick::Brick(int startX, int startY, int w, int col, int pts)
    : GameObject(startX, startY, col), width(w), points(pts) {}

void Brick::erase() const {
    ConsoleUI::gotoXY(x, y);
    for (int i = 0; i < width; i++) cout << " ";
}

// --- NORMAL BRICK (1 Hit) ---
NormalBrick::NormalBrick(int startX, int startY, int w, int col)
    : Brick(startX, startY, w, col, 10) {}

bool NormalBrick::takeHit() {
    erase();
    active = false;
    return true;
}

void NormalBrick::draw() const {
    if (!active) return;
    ConsoleUI::gotoXY(x, y);
    ConsoleUI::setColor(color);
    for (int i = 0; i < width; i++) cout << char(219);
    ConsoleUI::setColor(WHITE);
}

// --- REINFORCED BRICK (2 Hits) ---
ReinforcedBrick::ReinforcedBrick(int startX, int startY, int w)
    : Brick(startX, startY, w, RED, 30), hp(2) {}

bool ReinforcedBrick::takeHit() {
    hp--;
    if (hp <= 0) {
        erase();
        active = false;
        return true;
    }
    color = MAGENTA; // Cracked color
    draw();
    return false;
}

void ReinforcedBrick::draw() const {
    if (!active) return;
    ConsoleUI::gotoXY(x, y);
    ConsoleUI::setColor(color);
    for (int i = 0; i < width; i++) {
        cout << (hp == 2 ? char(219) : char(178));
    }
    ConsoleUI::setColor(WHITE);
}
