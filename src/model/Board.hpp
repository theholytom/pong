//
// Created by Tom Holý on 19.12.2024.
//

#ifndef BOARD_HPP
#define BOARD_HPP
#include "Ball.hpp"
#include "Platform.hpp"
#include <utility>
#include <cstddef>


class Board {
    size_t width, height;
    Ball ball;
    Platform playerLeft, playerRight;

public:
    Ball& getBall();
    std::pair<Platform&, Platform&> getPlayers();

    Board(size_t width, size_t height);

    void resetBoard();
    void checkCollisionsAndMove();
    void render();
};



#endif //BOARD_HPP
