#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

class GameObject {
protected:
    int x, y;
    int color;
    bool active;

public:
    GameObject(int startX, int startY, int col)
        : x(startX), y(startY), color(col), active(true) {}

    virtual ~GameObject() {}

    int getX() const { return x; }
    int getY() const { return y; }
    bool isActive() const { return active; }
    void setActive(bool status) { active = status; }

    // Pure Virtual Functions (Abstraction)
    virtual void draw() const = 0;
    virtual void erase() const = 0;
};

#endif
