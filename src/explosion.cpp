#include <cstdlib>

#include "console.h"
#include "explosion.h"

Explosion::Explosion(int centerX, int centerY, int radius, int boardWidth, int boardHeight)
    : centerX_(centerX), centerY_(centerY), targetRadius_(radius),
      boardWidth_(boardWidth), boardHeight_(boardHeight), currentRadius_(0),
      elapsedMs_(0), finished_(false) {
    buildRing();
    draw();
}

Explosion::~Explosion() { erase(); }

void Explosion::advance(int elapsedMs) {
    if (finished_) return;
    elapsedMs_ += elapsedMs;

    while (elapsedMs_ >= kRadiusStepMs && !finished_) {
        elapsedMs_ -= kRadiusStepMs;
        erase();
        ++currentRadius_;
        if (currentRadius_ > targetRadius_) {
            finished_ = true;
            return;
        }
        buildRing();
        draw();
    }
}

bool Explosion::isFinished() const { return finished_; }

void Explosion::draw() const {
    for (std::size_t i = 0; i < points_.size(); ++i) {
        const auto& point = points_.at(i);
        Console::putChar(point.first, point.second, '*', Console::randomBrightColor());
    }
}

void Explosion::erase() const {
    for (std::size_t i = 0; i < points_.size(); ++i) {
        const auto& point = points_.at(i);
        Console::eraseChar(point.first, point.second);
    }
}

void Explosion::buildRing() {
    points_.clear();
    if (currentRadius_ == 0) {
        addPoint(centerX_, centerY_);
        return;
    }

    for (int dy = -currentRadius_; dy <= currentRadius_; ++dy) {
        const int dx = currentRadius_ - std::abs(dy);
        addPoint(centerX_ - dx, centerY_ + dy);
        if (dx != 0) addPoint(centerX_ + dx, centerY_ + dy);
    }
}

void Explosion::addPoint(int x, int y) {
    if (x >= 0 && x < boardWidth_ && y >= 0 && y < boardHeight_) {
        points_.append({x, y});
    }
}
