#ifndef EXPLOSION_H
#define EXPLOSION_H

#include <utility>

#include "array_list.h"
#include "figure.h"

class Explosion : public Figure {
public:
    Explosion(int centerX, int centerY, int radius, int boardWidth, int boardHeight);
    ~Explosion() override;

    void advance(int elapsedMs);
    bool isFinished() const;
    void draw() const override;
    void erase() const override;

private:
    static constexpr int kRadiusStepMs = 500;

    int centerX_;
    int centerY_;
    int targetRadius_;
    int boardWidth_;
    int boardHeight_;
    int currentRadius_;
    int elapsedMs_;
    bool finished_;
    ArrayList<std::pair<int, int>> points_;

    void buildRing();
    void addPoint(int x, int y);
};

#endif
