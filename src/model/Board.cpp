//
// Created by Tom Holý on 19.12.2024.
//

#include "Board.hpp"

#include <iostream>

constexpr size_t PLATFORM_SIZE = 3;


Board::Board(size_t width, size_t height): width(width), height(height), ball(width / 2, height / 2), playerLeft(1, height / 2 - (PLATFORM_SIZE - 1) / 2 , PLATFORM_SIZE),
                                           playerRight(width - 1, height / 2 - (PLATFORM_SIZE - 1) / 2 , PLATFORM_SIZE) {
}


Ball& Board::getBall() {
    return ball;
}

std::pair<Platform&, Platform&> Board::getPlayers() {
    return {playerLeft, playerRight};
}

bool Board::isTherePlatform(char s) {
    switch (s) {
        case 'l':
            for (int k = 0; k < PLATFORM_SIZE; k++) {
                if (ball.getY() == playerLeft.getY() + k) {
                    return true;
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


void Board::checkCollisionsAndMove() {
    if (ball.getX() == 2 && isTherePlatform('l')) {
        // std::cout << "almost there left" << "\r\n";
        ball.bounceOfPlatform();
        ball.move();
    } else if (ball.getX() == width - 2 && isTherePlatform('r')) {
        // std::cout << "almost there right" << "\r\n";
        ball.bounceOfPlatform();
        ball.move();
    } else if (ball.getY() == 0 || ball.getY() == height) {
        ball.bounceOfWall();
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
        // std::cout << "scoring left" << "\r\n";
        playerRight.increaseScore();
        resetBoard();
    } else if ((ball.getX() == width - 1 && !isTherePlatform('r')) || ball.getX() >= width) {
        // std::cout << "scoring right" << "\r\n";
        playerLeft.increaseScore();
        resetBoard();
    } else {
        ball.move();
    }
}


void Board::resetBoard() {
    ball.resetPosition();
    playerLeft.resetPosition();
    playerRight.resetPosition();
}

bool isPlatform(size_t i, size_t j, Platform left, Platform right) {
    for (int k = 0; k < PLATFORM_SIZE; k++) {
        if ((j == left.getX() && i == left.getY() + k) || (j == right.getX() && i == right.getY() + k)) {
            return true;
        }
    }
    return false;
}

void Board::render() {
    // SCORE
    if (width >= 4) {
        std::cout << "\r\n";
        for (int i = 0; i < width / 2 - 2; i++) {
            std::cout << " ";
        }
        std::cout << playerLeft.getScore() << " : " << playerRight.getScore() << "\r\n";
    } else {
        std::cout << "To display score increase with of the board";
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



