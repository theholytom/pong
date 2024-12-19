//
// Created by Tom Holý on 19.12.2024.
//

#ifndef GAME_HPP
#define GAME_HPP
#include "model/Board.hpp"
#include <cstddef>


class Game {
    Board board;
    std::pair<size_t, size_t> score;

public:
    Game();
    ~Game();
    void start();
    void stop();
    void run();
    void render();
    Board getBoard();
    std::pair<size_t, size_t> getScore();
};



#endif //GAME_HPP
