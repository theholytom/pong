//
// Created by Tom Holý on 19.12.2024.
//

#include "Ball.hpp"
#include <iostream>

/// \brief Constructs a Ball object with a starting position.
/// \param startingX The starting x-coordinate of the ball.
/// \param startingY The starting y-coordinate of the ball.
Ball::Ball(size_t startingX, size_t startingY) {
    this->x = startingX;
    this->y = startingY;
    this->startingX = startingX;
    this->startingY = startingY;
    this->direction = static_cast<Direction>(rand() % 12);
}

/// \brief Moves the ball in its current direction.
void Ball::move() {
    switch (this->direction) {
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

/// \brief Bounces the ball off a wall by changing its direction.
void Ball::bounceOfWall() {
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

/// \brief Bounces the ball off a platform by changing its direction randomly.
void Ball::bounceOfPlatform() {
    if (this->direction < 6) {
        this->direction = static_cast<Direction>(rand() % 6 + 6);
    } else {
        this->direction = static_cast<Direction>(rand() % 6);
    }
}

/// \brief Resets the ball to its starting position and direction.
void Ball::resetPosition() {
    x = startingX;
    y = startingY;
    direction = static_cast<Direction>(rand() % 12);
}

/// \brief Gets the current direction of the ball.
/// \return The current direction of the ball.
Direction& Ball::getDirection() {
    return direction;
}

/// \brief Gets the current x-coordinate of the ball.
/// \return The current x-coordinate of the ball.
size_t& Ball::getX() {
    return x;
}

/// \brief Gets the current y-coordinate of the ball.
/// \return The current y-coordinate of the ball.
size_t& Ball::getY() {
    return y;
}

/// \brief Sets the x-coordinate of the ball.
/// \param x The new x-coordinate of the ball.
void Ball::setX(const size_t x) {
    this->x = x;
}

/// \brief Sets the y-coordinate of the ball.
/// \param y The new y-coordinate of the ball.
void Ball::setY(const size_t y) {
    this->y = y;
}

/// \brief Sets the direction of the ball.
/// \param dir The new direction of the ball.
void Ball::setDirection(Direction dir) {
    this->direction = dir;
}


/// \brief Overloads the output stream operator for the Ball class.
/// \param o The output stream.
/// \param ball The ball object to output.
/// \return The output stream.
std::ostream & operator<< (std::ostream & o, Ball ball) {
    o << "Ball x: " << ball.x << ", y: " << ball.y << ", direction: " << ball.direction;
    return o;
}