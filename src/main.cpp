

#include <iostream>
#include <ostream>
#include "model/Ball.hpp"



int main() {
    Ball ball;
    std::cout << ball << std::endl;
    ball.move();
    std::cout << ball << std::endl;
    return 0;
}
