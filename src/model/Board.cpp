//
// Created by Tom Holý on 19.12.2024.
//

#include "Board.hpp"

#include <iostream>

constexpr size_t PLATFORM_SIZE = 5;

/// \brief Constructs a Board object with specified width and height, and initializes the ball and players.
Board::Board(size_t width, size_t height): width(width), height(height), ball(width / 2, height / 2), playerLeft(1, height / 2 - (PLATFORM_SIZE - 1) / 2 , PLATFORM_SIZE),
                                           playerRight(width - 1, height / 2 - (PLATFORM_SIZE - 1) / 2 , PLATFORM_SIZE) {
}

/// \brief Gets the ball object.
/// \return Reference to the ball object.
Ball& Board::getBall() {
    return ball;
}

/// \brief Gets the player platforms.
/// \return Pair of references to the left and right player platforms.
std::pair<Platform&, Platform&> Board::getPlayers() {
    return {playerLeft, playerRight};
}

/// \brief Checks if there is a platform at the ball's position.
/// \param s Character indicating which side ('l' for left, 'r' for right) to check.
/// \return True if there is a platform, false otherwise.
bool Board::isTherePlatform(char s) {
    switch (s) {
        case 'l':
            for (int k = 0; k < PLATFORM_SIZE; k++) {
                if (ball.getY() == playerLeft.getY() + k) {
                    return true;
                }
                if (ball.getDirection() == STEEP_UP_LEFT && ball.getY() == playerLeft.getY() + k) {
                    // Additional condition for steep direction
                }
            }
            return false;
        case 'r':
            for (int k = 0; k < PLATFORM_SIZE; k++) {
                if (ball.getY() == playerRight.getY() + k) {
                    return true;
                }
            }
            return false;
    }
    return false;
}

/// \brief Checks for collisions and moves the ball accordingly.
void Board::checkCollisionsAndMove() {
    if (ball.getX() == 2 && isTherePlatform('l')) {
        ball.bounceOfPlatform();
        ball.move();
    } else if (ball.getX() == width - 2 && isTherePlatform('r')) {
        ball.bounceOfPlatform();
        ball.move();
    } else if (ball.getY() == height + 1) {
        ball.setY(ball.getY() - 1);
        ball.bounceOfWall();
        ball.move();
    } else if (ball.getY() > height + 2) { // size_t overflow
        ball.setY(ball.getY() + 1);
        ball.bounceOfWall();
        ball.move();
    } else if ((ball.getX() == 0 && !isTherePlatform('l')) || ball.getX() > width + 100000) { // size_t overflow
        playerRight.increaseScore();
        resetBoard();
    } else if ((ball.getX() == width - 1 && !isTherePlatform('r')) || ball.getX() >= width) {
        playerLeft.increaseScore();
        resetBoard();
    } else if (ball.getY() == 0 || ball.getY() == height) {
        ball.bounceOfWall();
        ball.move();
    } else {
        ball.move();
    }
}

/// \brief Resets the board to its initial state.
void Board::resetBoard() {
    ball.resetPosition();
    playerLeft.resetPosition();
    playerRight.resetPosition();
}

/// \brief Checks if a given position is occupied by a platform.
/// \param i Row index.
/// \param j Column index.
/// \param left Left platform.
/// \param right Right platform.
/// \return True if the position is occupied by a platform, false otherwise.
bool isPlatform(size_t i, size_t j, Platform left, Platform right) {
    for (int k = 0; k < PLATFORM_SIZE; k++) {
        if ((j == left.getX() && i == left.getY() + k) || (j == right.getX() && i == right.getY() + k)) {
            return true;
        }
    }
    return false;
}

/// \brief Renders the board, including the ball, platforms, and score.
void Board::render() {
    // SCORE
    if (width >= 4) {
        std::cout << "\r\n";
        for (int i = 0; i < width / 2 - 2; i++) {
            std::cout << " ";
        }
        std::cout << playerLeft.getScore() << " : " << playerRight.getScore() << "\r\n";
    } else {
        std::cout << "To display score increase width of the board";
    }

    // UPPER BARRIER
    for (int i = 0; i <= width; i++) {
        std::cout << "#";
    }
    std::cout << "\r\n";

    for (int i = 0; i <= height; i++) {
        for (int j = 0; j <= width; j++) {
            if (j == 0 || j == width) {
                std::cout << "#";
            } else if (j == ball.getX() && i == ball.getY()) {
                std::cout << "\u25CF";
            } else if (j == width / 2) {
                std::cout << ".";
            } else if (isPlatform(i, j, playerLeft, playerRight)) {
                std::cout << "|";
            } else {
                std::cout << " ";
            }
        }
        std::cout << "\r\n";
    }

    // BOTTOM BARRIER
    for (int i = 0; i <= width; i++) {
        std::cout << "#";
    }
    std::cout << "\r\n";
}