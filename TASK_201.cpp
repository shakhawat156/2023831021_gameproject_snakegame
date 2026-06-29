#include <SFML/Graphics.hpp>
#include "Snake.h"
#include "Food.h"
#include <iostream>
void resetGame(Snake& snake, Food& food, int& score, bool& gameOver) {
    snake = Snake();
    food = Food();
    score = 0;
    gameOver = false;
}
int main() {
    sf::RenderWindow window(sf::VideoMode(600, 600), "Snake Game");
    Snake snake;
    Food food;
    int score = 0;
    bool gameOver = false;
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cout << "Font load failed!" << std::endl;
        return -1;
    }
    sf::Text scoreText;
    scoreText.setFont(font);
    scoreText.setCharacterSize(20);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition(10.f, 10.f);
    sf::Text gameOverText;
    gameOverText.setFont(font);
    gameOverText.setCharacterSize(30);
    gameOverText.setFillColor(sf::Color::Red);
    gameOverText.setPosition(200.f, 150.f);
    gameOverText.setString("GAME OVER\nCLICK TO RESTART");
    sf::RectangleShape block(sf::Vector2f(20.f, 20.f));
    sf::Clock clock;
    float delay = 0.15f;
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            if (gameOver && event.type == sf::Event::MouseButtonPressed) {
                resetGame(snake, food, score, gameOver);
                clock.restart();
            }
        }
        if (!gameOver) {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
                snake.setDirection({ 0, -1 });
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
                snake.setDirection({ 0, 1 });
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
                snake.setDirection({ -1, 0 });
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
                snake.setDirection({ 1, 0 });
        }
        if (!gameOver && clock.getElapsedTime().asSeconds() > delay) {
            snake.move();
            sf::Vector2i head = snake.getHead();
            if (head.x < 0 || head.x >= 20 || head.y < 0 || head.y >= 20)
                gameOver = true;
            if (snake.checkSelfCollision())
                gameOver = true;
            if (head == food.getPosition()) {
                snake.grow();
                food.respawn(snake.getBody());
                score++;
            }
            clock.restart();
        }
        scoreText.setString("Score: " + std::to_string(score));
        window.clear();
        block.setFillColor(sf::Color::Red);
        block.setPosition(food.getPosition().x * 20, food.getPosition().y * 20);
        window.draw(block);
        block.setFillColor(sf::Color::Green);
        for (auto& s : snake.getBody()) {
            block.setPosition(s.x * 20, s.y * 20);
            window.draw(block);
        }
        window.draw(scoreText);
        if (gameOver) {
            window.draw(gameOverText);
        }
        window.display();
    }
    return 0;
}