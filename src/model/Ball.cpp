//
// Created by Tom Holý on 19.12.2024.
//

#include "Ball.hpp"
#include <iostream>


Ball::Ball(size_t startingX, size_t startingY) {
    this->x = startingX;
    this->y = startingY;
    this->startingX = startingX;
    this->startingY = startingY;
    this->direction = DOWN_RIGHT;
}

void Ball::move() {
    switch (direction) {
        case STOP:
            break;
        case UP_LEFT:
            x--; y--;
            break;
        case STEEP_UP_LEFT:
            x--; y -= 2;
            break;
        case SHALLOW_UP_LEFT:
            x -= 2; y--;
            break;
        case DOWN_LEFT:
            x--; y++;
            break;
        case STEEP_DOWN_LEFT:
            x--; y += 2;
            break;
        case SHALLOW_DOWN_LEFT:
            x -= 2; y++;
            break;
        case UP_RIGHT:
            x++; y--;
            break;
        case STEEP_UP_RIGHT:
            x++; y -= 2;
            break;
        case SHALLOW_UP_RIGHT:
            x += 2; y--;
            break;
        case DOWN_RIGHT:
            x++; y++;
            break;
        case STEEP_DOWN_RIGHT:
            x++; y += 2;
            break;
        case SHALLOW_DOWN_RIGHT:
            x += 2; y++;
    }
}

void Ball::resetPosition() {
    x = startingX;
    y = startingY;
    direction = STOP;
}



Direction Ball::getDirection() const {
    return direction;
}

size_t Ball::getX() const {
    return x;
}

size_t Ball::getY() const {
    return y;
}

void Ball::setX(const size_t x) {
    this->x = x;
}

void Ball::setY(const size_t y) {
    this->y = y;
}

std::ostream & operator<< (std::ostream & o, Ball ball) {
    o << "Ball x: " << ball.x << ", y: " << ball.y << ", direction: " << ball.direction;
    return o;
}

