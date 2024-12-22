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

#include "Game.hpp"
#include <iostream>

void printHelp() {
    std::cout << R"(How to operate with this project:

To build, run commands:
mkdir build -> cd build -> cmake .. -> make -> ./PCC_semestral_project

To control, use:
q - quit the game
r - reset the game
w - move player on the left up
s - move player on the left down
o - move player on the right up
l - move player on the right down
)" << std::endl;
}

int main(int argc, char* argv[]) {
    if (argc == 2) {
        if (std::string(argv[1]) == "--help") {
            printHelp();
            return 0;
        }
        std::cerr << "Neplatný argument. Použijte --help pro zobrazení nápovědy.\n";
        return 1;
    }
    Game game;
    game.start();
    return 0;
}



