//
// Created by Tom Holý on 19.12.2024.
//

#ifndef BALL_HPP
#define BALL_HPP
#include "Direction.cpp"
#include <cstddef>
#include <ostream>


class Ball {
    size_t x, y, startingX, startingY;
    Direction direction;
public:
    Ball(size_t startingX, size_t startingY);
    void move();

    void resetPosition();
    [[nodiscard]] inline size_t getX() const;
    [[nodiscard]] inline size_t getY() const;
    inline Direction getDirection() const;

    void setX(size_t x);
    void setY(size_t y);

    friend std::ostream & operator<< (std::ostream & o, Ball ball);
};



#endif //BALL_HPP
