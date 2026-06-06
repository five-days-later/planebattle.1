#pragma once

class GameObject {
protected:
    int x, y;
    int w, h;
    char sym;
public:
    GameObject(int x, int y, int w, int h, char s)
        : x(x), y(y), w(w), h(h), sym(s) {}

    int getX() const { return x; }
    int getY() const { return y; }
    int getW() const { return w; }
    int getH() const { return h; }
    char getSym() const { return sym; }

    bool hits(const GameObject& o) const {
        return !(x + w <= o.x || o.x + o.w <= x ||
                 y + h <= o.y || o.y + o.h <= y);
    }
};
