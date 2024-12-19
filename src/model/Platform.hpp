//
// Created by Tom Holý on 19.12.2024.
//

#ifndef PLATFORM_HPP
#define PLATFORM_HPP

#include <cstddef>



class Platform {
    size_t x, y, platformSize;

public:
    Platform(size_t x, size_t y, size_t platformSize);

    void tick();
    void move();
    [[nodiscard]] size_t getX() const;
    [[nodiscard]] size_t getY() const;
    [[nodiscard]] size_t getPlatformSize() const;

    void setX();
    void setY();
};



#endif //PLATFORM_HPP
