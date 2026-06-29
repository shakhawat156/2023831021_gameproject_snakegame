#include "Food.h"
#include <cstdlib>
#include <ctime>
Food::Food() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    position = sf::Vector2i(5, 5);
}
void Food::respawn(const std::deque<sf::Vector2i>& snakeBody) {
    bool valid = false;
    while (!valid) {
        valid = true;
        position.x = std::rand() % 20;
        position.y = std::rand() % 20;
        for (auto& s : snakeBody) {
            if (s == position) {
                valid = false;
                break;
            }
        }
    }
}
sf::Vector2i Food::getPosition() const {
    return position;
}