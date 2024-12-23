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
    void bounceOfWall();
    void bounceOfPlatform();
    size_t& getX();
    size_t& getY();
    Direction& getDirection();

    void setX(size_t x);
    void setY(size_t y);
    void setDirection(Direction x);

    friend std::ostream & operator<< (std::ostream & o, Ball ball);
};



#endif //BALL_HPP
