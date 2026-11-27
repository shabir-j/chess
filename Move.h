#ifndef MOVE_H
#define MOVE_H

// coords use x=0-7 (a-h), y=0-7 (ranks 1-8)
struct Move {
    int startX, startY, endX, endY;
    char promotion = 'Q';
};

#endif
