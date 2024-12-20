//
// Created by Tom Holý on 19.12.2024.
//

#include "Platform.hpp"

Platform::Platform(size_t startingX, size_t startingY, size_t size): x(startingX), y(startingY), platformSize(size),
                                                                     score(0), startingX(startingX), startingY(startingY) {
}

void Platform::moveUp() {
    y--;
}

void Platform::moveDown() {
    y++;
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

size_t Platform::getX() const {
    return x;
}

size_t Platform::getY() const {
    return y;
}

size_t Platform::getScore() const {
    return score;
}

size_t Platform::getPlatformSize() const {
    return platformSize;
}

void Platform::setX(const size_t x) {
    this->x = x;
}

void Platform::setY(const size_t y) {
    this->y = y;
}