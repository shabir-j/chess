#ifndef MOVE_H
#define MOVE_H

// coords use x=0-7 (a-h), y=0-7 (ranks 1-8)
struct Move {
    int startX, startY, endX, endY;
    char promotion = 'Q';

public:
    bool isValid() const { 
        return startX >= 0 && startX < 8 && startY >= 0 && startY < 8 && endX >= 0 && endX < 8 && endY >= 0 && endY < 8; 
    }
};

#endif
