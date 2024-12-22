//
// Created by Tom Holý on 19.12.2024.
//

#include "Platform.hpp"

/// \brief Constructs a Platform object with a starting position and size.
/// \param startingX The starting x-coordinate of the platform.
/// \param startingY The starting y-coordinate of the platform.
/// \param size The size of the platform.
Platform::Platform(size_t startingX, size_t startingY, size_t size): x(startingX), y(startingY), platformSize(size),
                                                                     score(0), startingX(startingX), startingY(startingY) {
}

/// \brief Moves the platform up by one unit.
void Platform::moveUp() {
    if (y > 0) y--;
}

/// \brief Moves the platform down by one unit.
void Platform::moveDown() {
    if (y < 2 * startingY) y++;
}

/// \brief Resets the platform to its starting position.
void Platform::resetPosition() {
    x = startingX;
    y = startingY;
}

/// \brief Increases the score of the platform.
void Platform::increaseScore() {
    score++;
}

/// \brief Resets the score of the platform to zero.
void Platform::resetScore() {
    score = 0;
}

/// \brief Gets the current x-coordinate of the platform.
/// \return Reference to the current x-coordinate of the platform.
size_t& Platform::getX() {
    return x;
}

/// \brief Gets the current y-coordinate of the platform.
/// \return Reference to the current y-coordinate of the platform.
size_t& Platform::getY() {
    return y;
}

/// \brief Gets the current score of the platform.
/// \return Reference to the current score of the platform.
size_t& Platform::getScore() {
    return score;
}

/// \brief Gets the size of the platform.
/// \return Reference to the size of the platform.
size_t& Platform::getPlatformSize() {
    return platformSize;
}

/// \brief Sets the x-coordinate of the platform.
/// \param x The new x-coordinate of the platform.
void Platform::setX(const size_t x) {
    this->x = x;
}

/// \brief Sets the y-coordinate of the platform.
/// \param y The new y-coordinate of the platform.
void Platform::setY(const size_t y) {
    this->y = y;
}