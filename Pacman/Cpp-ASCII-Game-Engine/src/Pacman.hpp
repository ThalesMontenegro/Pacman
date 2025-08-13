#pragma once

class Pacman {
public:
    Pacman() : x(0), y(0) {}

    void setPosition(int px, int py) {
        x = px;
        y = py;
    }

    int getX() const { return x; }
    int getY() const { return y; }

private:
    int x, y;
};
