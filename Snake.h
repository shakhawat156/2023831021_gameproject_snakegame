#pragma once
#include <SFML/Graphics.hpp>
#include <deque>
class Snake {
private:
    std::deque<sf::Vector2i> body;
    sf::Vector2i direction;
    bool growFlag;
public:
    Snake();
    void setDirection(sf::Vector2i dir);
    void move();
    void grow();
    bool checkSelfCollision() const;

    std::deque<sf::Vector2i> getBody() const;
    sf::Vector2i getHead() const;
};