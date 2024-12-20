//
// Created by Tom Holý on 19.12.2024.
//

#include "Board.hpp"

#include <iostream>

constexpr size_t PLATFORM_SIZE = 3;


Board::Board(size_t width, size_t height): width(width), height(height), ball(width / 2, height / 2), playerLeft(1, height / 2 - (PLATFORM_SIZE - 1) / 2 , PLATFORM_SIZE),
                                           playerRight(width - 1, height / 2 - (PLATFORM_SIZE - 1) / 2 , PLATFORM_SIZE) {
}


Ball Board::getBall() const {
    return ball;
}

std::pair<Platform, Platform> Board::getPlayers() {
    return {playerLeft, playerRight};
}

void Board::resetBoard() {
    ball.resetPosition();
    playerLeft.resetPosition();
    playerRight.resetPosition();
}

void Board::render() {

    // SCORE
    if (width >= 4) {
        for (int i = 0; i < width / 2 - 2; i++) {
            std::cout << " ";
        }
        std::cout << playerLeft.getScore() << " : " << playerRight.getScore() << "\n";
    } else {
        std::cout << "To display score increase with of the board";
    }

    // UPPER BARRIER
    for (int i = 0; i <= width; i++) {
        std::cout << "#";
    }
    std::cout << "\n";

    for (int i = 0; i <= width; i++) {

    }

    // BOTTOM BARRIER
    for (int i = 0; i <= width; i++) {
        std::cout << "#";
    }
}

