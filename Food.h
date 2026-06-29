#pragma once
#include <SFML/Graphics.hpp>
#include <deque>
class Food {
private:
    sf::Vector2i position;
public:
    Food();
    void respawn(const std::deque<sf::Vector2i>& snakeBody);
    sf::Vector2i getPosition() const;
};