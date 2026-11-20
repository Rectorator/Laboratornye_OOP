#include <cstdlib>

#include "console.h"
#include "line.h"

Line::Line(int length, int boardWidth, int boardHeight, bool epilepsy)
    : length_(length), boardWidth_(boardWidth), boardHeight_(boardHeight),
      axisExtent_(boardHeight), perp_(std::rand() % boardWidth), step_(0),
      wholeLength_(0), finished_(false),
      colorCode_(epilepsy ? Console::randomBrightColor() : Console::Green) {}

Line::~Line() {
    erase();
}

bool Line::isFinished() const { return finished_; }

void Line::draw() const {
    for (std::size_t i = 0; i < body_.size(); ++i) body_.at(i)->draw();
}

void Line::erase() const {
    for (std::size_t i = 0; i < body_.size(); ++i) body_.at(i)->erase();
}

void Line::eraseTail() {
    if (body_.empty()) return;
    const std::size_t tailIndex = body_.size() - 1;
    body_.at(tailIndex)->erase();
    body_.remove(tailIndex);
}

bool Line::explode(int& x, int& y) {
    if (finished_ || body_.empty()) return false;

    x = body_.at(0)->x();
    y = body_.at(0)->y();
    --length_;
    while (static_cast<int>(body_.size()) > length_) eraseTail();
    if (length_ == 0) finished_ = true;
    return true;
}

void Line::advance() {
    if (finished_) return;

    const int headPos = headPositionAt(wholeLength_);
    if (headPos >= axisExtent_) {
        eraseTail();
    } else {
        while (static_cast<int>(body_.size()) >= length_) eraseTail();
    }
    if (headPos >= 0 && headPos < axisExtent_) {
        int x, y;
        coordsFor(headPos, step_, x, y);
        if (x >= 0 && x < boardWidth_ && y >= 0 && y < boardHeight_) {
            body_.insert(0, std::make_unique<Symbol>(x, y, randomGlyph(), colorCode_));
            body_.at(0)->draw();
        }
    }

    ++step_;
    if (step_ % 3 < 2) ++wholeLength_;
    if (wholeLength_ >= axisExtent_ && body_.empty()) finished_ = true;
}

int Line::headPositionAt(int wholeLength) const { return wholeLength; }

void Line::coordsFor(int axisPos, int step, int& x, int& y) const {
    const int offset = step % 3;
    x = perp_;
    y = (boardHeight_ - 1) - axisPos;
    if (offset == 1) ++x;
    if (offset == 2) --x;
}

char Line::randomGlyph() {
    static const char glyphs[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ*+-/=.";
    return glyphs[std::rand() % (sizeof(glyphs) - 1)];
}

Symbol::Symbol(int x, int y, char ch, int colorCode)
    : x_(x), y_(y), ch_(ch), colorCode_(colorCode) {}

void Symbol::draw() const { Console::putChar(x_, y_, ch_, colorCode_); }
void Symbol::erase() const { Console::eraseChar(x_, y_); }
int Symbol::x() const { return x_; }
int Symbol::y() const { return y_; }
