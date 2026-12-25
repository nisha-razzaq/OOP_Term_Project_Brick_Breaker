#ifndef ENTITIES_H
#define ENTITIES_H

#include "GameObject.h"

class Paddle : public GameObject {
private:
    int width;
    int minX, maxX;

public:
    Paddle(int startX, int startY, int w, int leftBound, int rightBound);
    int getWidth() const { return width; }

    void expand();
    void resetWidth();
    void moveLeft();
    void moveRight();

    void draw() const override;
    void erase() const override;
};

class Ball : public GameObject {
private:
    int dx, dy;

public:
    Ball(int startX, int startY);

    void bounceX() { dx = -dx; }
    void bounceY() { dy = -dy; }
    void setDirection(int newDX, int newDY) { dx = newDX; dy = newDY; }

    void reset(int startX, int startY);
    void move();

    void draw() const override;
    void erase() const override;
};

class PowerUp : public GameObject {
private:
    char type; // 'W' = Wide Paddle, 'L' = Extra Life

public:
    PowerUp(int startX, int startY, char t);
    char getType() const { return type; }

    void fall(int bottomBound);
    void draw() const override;
    void erase() const override;
};

#endif
