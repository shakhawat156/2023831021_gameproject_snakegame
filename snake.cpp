#include "Snake.h"
Snake::Snake() {
    body.push_back(sf::Vector2i(10, 10));
    direction = sf::Vector2i(1, 0);
    growFlag = false;
}
void Snake::setDirection(sf::Vector2i dir) {
    if (body.size() > 1 && dir == -direction) return;
    direction = dir;
}
void Snake::move() {
    sf::Vector2i newHead = body.front() + direction;
    body.push_front(newHead);
    if (growFlag) {
        growFlag = false;
    }
    else {
        body.pop_back();
    }
}
void Snake::grow() {
    growFlag = true;
}
bool Snake::checkSelfCollision() const {
    sf::Vector2i head = body.front();
    for (size_t i = 1; i < body.size(); i++) {
        if (body[i] == head) return true;
    }
    return false;
}
std::deque<sf::Vector2i> Snake::getBody() const {
    return body;
}
sf::Vector2i Snake::getHead() const {
    return body.front();
}