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
    this->direction = static_cast<Direction>(rand() % 12);
}

void Ball::move() {
    switch (direction) {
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

void Ball::bounceOfWall() {
    // std::cout << "bouncing" << "\r\n";
    switch (this->direction) {
        case UP_LEFT:
            this->direction = DOWN_LEFT;
            break;
        case STEEP_UP_LEFT:
            this->direction = STEEP_DOWN_LEFT;
            break;
        case SHALLOW_UP_LEFT:
            this->direction = SHALLOW_DOWN_LEFT;
            break;
        case DOWN_LEFT:
            this->direction = UP_LEFT;
            break;
        case STEEP_DOWN_LEFT:
            this->direction = STEEP_UP_LEFT;
            break;
        case SHALLOW_DOWN_LEFT:
            this->direction = SHALLOW_UP_LEFT;
            break;
        case UP_RIGHT:
            this->direction = DOWN_RIGHT;
            break;
        case STEEP_UP_RIGHT:
            this->direction = STEEP_DOWN_RIGHT;
            break;
        case SHALLOW_UP_RIGHT:
            this->direction = SHALLOW_DOWN_RIGHT;
            break;
        case DOWN_RIGHT:
            this->direction = UP_RIGHT;
            break;
        case STEEP_DOWN_RIGHT:
            this->direction = STEEP_UP_RIGHT;
            break;
        case SHALLOW_DOWN_RIGHT:
            this->direction = SHALLOW_UP_RIGHT;
            break;
    }
}

void Ball::bounceOfPlatform() {
    if (this->direction < 6) {
        this->direction = static_cast<Direction>(rand() % 6 + 6);
    } else {
        this->direction = static_cast<Direction>(rand() % 6);
    }
}



void Ball::resetPosition() {
    x = startingX;
    y = startingY;
    direction = static_cast<Direction>(rand() % 12);
}



Direction& Ball::getDirection() {
    return direction;
}

size_t& Ball::getX() {
    return x;
}

size_t& Ball::getY() {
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

