//
// Created by Tom Holý on 19.12.2024.
//

#ifndef PLATFORM_HPP
#define PLATFORM_HPP

#include <cstddef>



class Platform {
    size_t x, y, platformSize, score, startingX, startingY;

public:
    Platform(size_t startingX, size_t startingY, size_t size);

    void tick();
    void moveUp();
    void moveDown();
    void resetPosition();
    [[nodiscard]] size_t getX() const;
    [[nodiscard]] size_t getY() const;
    [[nodiscard]] size_t getPlatformSize() const;
    [[nodiscard]] size_t getScore() const;

    void increaseScore();
    void resetScore();

    void setX(size_t x);
    void setY(size_t y);
};



#endif //PLATFORM_HPP
