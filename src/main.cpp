#include "Game.hpp"
#include <iostream>

/// \brief Prints help instructions for operating the project.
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

/// \brief Main function to start the game or display help instructions.
/// \param argc Number of command-line arguments.
/// \param argv Array of command-line arguments.
int main(int argc, char* argv[]) {
    // Check if the user passed the --help argument
    if (argc == 2) {
        if (std::string(argv[1]) == "--help") {
            printHelp();
            return 0;
        }
        std::cerr << "Neplatný argument. Použijte --help pro zobrazení nápovědy.\n";
        return 1;
    }
    // Create a Game object and start the game
    Game game;
    game.start();
    return 0;
}