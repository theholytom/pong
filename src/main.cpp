//
//
// #include <iostream>
// #include <ostream>
// #include "model/Ball.hpp"
//
//
//
// int main() {
//     Ball ball;
//     std::cout << ball << std::endl;
//     ball.move();
//     std::cout << ball << std::endl;
//     return 0;
// }

#include <stdio.h>
#include <unistd.h>
#include <termios.h>
#include <ctype.h>
#include <iostream>
#include <condition_variable>

#include "Game.hpp"


int main() {
    Game game;
    game.start();
    return 0;
}


