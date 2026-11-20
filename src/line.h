#ifndef LINE_H
#define LINE_H

#include <memory>

#include "figure.h"
#include "linked_list.h"

class Symbol {
public:
    Symbol(int x, int y, char ch, int colorCode);
    void draw() const;
    void erase() const;
    int x() const;
    int y() const;

private:
    int x_, y_;
    char ch_;
    int colorCode_;
};

class Line : public Figure {
public:
    Line(int length, int boardWidth, int boardHeight, bool epilepsy);
    ~Line() override;

    bool isFinished() const;
    void advance();
    bool explode(int& x, int& y);
    void draw() const override;
    void erase() const override;

private:
    int length_;
    int boardWidth_, boardHeight_;
    int axisExtent_;
    int perp_;
    int step_;
    int wholeLength_;
    bool finished_;
    int colorCode_;
    LinkedList<std::unique_ptr<Symbol>> body_;

    void eraseTail();
    int headPositionAt(int step) const;
    void coordsFor(int axisPos, int step, int& x, int& y) const;
    static char randomGlyph();
};

#endif
