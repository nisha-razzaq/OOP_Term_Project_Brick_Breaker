#ifndef BRICKS_H
#define BRICKS_H

#include "GameObject.h"

class Brick : public GameObject {
protected:
    int width;
    int points;

public:
    Brick(int startX, int startY, int w, int col, int pts);
    int getWidth() const { return width; }
    int getPoints() const { return points; }

    virtual bool takeHit() = 0; // Pure virtual for Polymorphism
    void erase() const override;
};

class NormalBrick : public Brick {
public:
    NormalBrick(int startX, int startY, int w, int col);
    bool takeHit() override;
    void draw() const override;
};

class ReinforcedBrick : public Brick {
private:
    int hp;

public:
    ReinforcedBrick(int startX, int startY, int w);
    bool takeHit() override;
    void draw() const override;
};

#endif
