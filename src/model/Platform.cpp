//
// Created by Tom Holý on 19.12.2024.
//

#include "Platform.hpp"

Platform::Platform(size_t startingX, size_t startingY, size_t size): x(startingX), y(startingY), platformSize(size),
                                                                     score(0), startingX(startingX), startingY(startingY) {
}

void Platform::moveUp() {
    if (y > 0) y--;
}

void Platform::moveDown() {
    if (y < 2 * startingY) y++;
}

void Platform::resetPosition() {
    x = startingX;
    y = startingY;
}

void Platform::increaseScore() {
    score++;
}

void Platform::resetScore() {
    score = 0;
}

size_t& Platform::getX() {
    return x;
}

size_t& Platform::getY() {
    return y;
}

size_t& Platform::getScore() {
    return score;
}

size_t& Platform::getPlatformSize() {
    return platformSize;
}

void Platform::setX(const size_t x) {
    this->x = x;
}

void Platform::setY(const size_t y) {
    this->y = y;
}