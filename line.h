#ifndef LINE_H
#define LINE_H

class Line {
public:
    Line(int length, int boardWidth, int boardHeight, bool epilepsy);
    ~Line();
    bool isFinished();
    void advance();

private:
    int length_;
    int boardWidth_, boardHeight_;
};

#endif
