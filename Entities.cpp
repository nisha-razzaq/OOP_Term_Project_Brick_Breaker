#include "Entities.h"
#include "ConsoleUI.h"
#include <iostream>

using namespace std;

// --- PADDLE ---
Paddle::Paddle(int startX, int startY, int w, int leftBound, int rightBound)
    : GameObject(startX, startY, CYAN), width(w), minX(leftBound), maxX(rightBound) {}

void Paddle::expand() {
    erase();
    if (width < 14) width += 3;
    if (x + width >= maxX) x = maxX - width;
}

void Paddle::resetWidth() {
    erase();
    width = 8;
}

void Paddle::moveLeft() {
    if (x > minX) {
        erase();
        x -= 2;
        if (x < minX) x = minX;
    }
}

void Paddle::moveRight() {
    if (x + width < maxX) {
        erase();
        x += 2;
        if (x + width > maxX) x = maxX - width;
    }
}

void Paddle::draw() const {
    ConsoleUI::gotoXY(x, y);
    ConsoleUI::setColor(color);
    for (int i = 0; i < width; i++) cout << char(219);
    ConsoleUI::setColor(WHITE);
}

void Paddle::erase() const {
    ConsoleUI::gotoXY(x, y);
    for (int i = 0; i < width; i++) cout << " ";
}

// --- BALL ---
Ball::Ball(int startX, int startY)
    : GameObject(startX, startY, YELLOW), dx(1), dy(-1) {}

void Ball::reset(int startX, int startY) {
    erase();
    x = startX;
    y = startY;
    dx = 1;
    dy = -1;
}

void Ball::move() {
    erase();
    x += dx;
    y += dy;
}

void Ball::draw() const {
    ConsoleUI::gotoXY(x, y);
    ConsoleUI::setColor(color);
    cout << "O";
    ConsoleUI::setColor(WHITE);
}

void Ball::erase() const {
    ConsoleUI::gotoXY(x, y);
    cout << " ";
}

// --- POWER-UP ---
PowerUp::PowerUp(int startX, int startY, char t)
    : GameObject(startX, startY, (t == 'W' ? GREEN : CYAN)), type(t) {}

void PowerUp::fall(int bottomBound) {
    if (!active) return;
    erase();
    y++;
    if (y >= bottomBound) active = false;
}

void PowerUp::draw() const {
    if (!active) return;
    ConsoleUI::gotoXY(x, y);
    ConsoleUI::setColor(color);
    cout << "[" << type << "]";
    ConsoleUI::setColor(WHITE);
}

void PowerUp::erase() const {
    ConsoleUI::gotoXY(x, y);
    cout << "   ";
}
