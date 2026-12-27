#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>
#include <deque>
#include <vector>

const int COLS = 30;
const int ROWS = 20;
const int CELL = 16;
const float DELAY = 0.1f;

enum class Dir { Down, Left, Right, Up };

Dir opposite(Dir d)
{
    switch (d)
    {
        case Dir::Down:  return Dir::Up;
        case Dir::Up:    return Dir::Down;
        case Dir::Left:  return Dir::Right;
        default:         return Dir::Left;
    }
}

struct Point
{
    int x, y;
    bool operator==(const Point& o) const { return x == o.x && y == o.y; }
};

class Game
{
public:
    std::deque<Point> snake{{10, 10}, {9, 10}, {8, 10}, {7, 10}};
    Point fruit{-1, -1};

    Game() { spawnFruit(); }

    void turn(Dir d)
    {
        Dir last = turns.empty() ? dir : turns.back();

        if (turns.size() < 2 && d != last && d != opposite(last))
            turns.push_back(d);
    }

    void tick()
    {
        if (!turns.empty())
        {
            dir = turns.front();
            turns.pop_front();
        }

        Point head = snake.front();

        if (dir == Dir::Down)  head.y++;
        if (dir == Dir::Up)    head.y--;
        if (dir == Dir::Left)  head.x--;
        if (dir == Dir::Right) head.x++;
        head.x = (head.x + COLS) % COLS;
        head.y = (head.y + ROWS) % ROWS;

        bool ate = head == fruit;

        snake.push_front(head);
        if (!ate)
            snake.pop_back();
        for (std::size_t i = 1; i < snake.size(); i++)
        {
            if (snake[i] == head)
            {
                snake.resize(i);
                break;
            }
        }

        if (ate)
            spawnFruit();
    }

private:
    Dir dir = Dir::Down;
    std::deque<Dir> turns;

    bool onSnake(const Point& p) const
    {
        for (const Point& s : snake)
            if (s == p)
                return true;
        return false;
    }
    void spawnFruit()
    {
        std::vector<Point> freeCells;

        for (int x = 0; x < COLS; x++)
            for (int y = 0; y < ROWS; y++)
                if (!onSnake({x, y}))
                    freeCells.push_back({x, y});

        if (freeCells.empty())
            fruit = {-1, -1};
        else
            fruit = freeCells[std::rand() % freeCells.size()];
    }
};

void handleKey(Game& game, sf::Keyboard::Key key)
{
    if (key == sf::Keyboard::Up)    game.turn(Dir::Up);
    if (key == sf::Keyboard::Down)  game.turn(Dir::Down);
    if (key == sf::Keyboard::Left)  game.turn(Dir::Left);
    if (key == sf::Keyboard::Right) game.turn(Dir::Right);
}

void draw(sf::RenderWindow& window, const Game& game)
{
    sf::RectangleShape rect(sf::Vector2f(CELL, CELL));

    window.clear();

    rect.setFillColor(sf::Color::Green);
    for (const Point& p : game.snake)
    {
        rect.setPosition(p.x * CELL, p.y * CELL);
        window.draw(rect);
    }

    rect.setFillColor(sf::Color::Red);
    rect.setPosition(game.fruit.x * CELL, game.fruit.y * CELL);
    window.draw(rect);

    window.display();
}

int main()
{
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    sf::RenderWindow window(sf::VideoMode(COLS * CELL, ROWS * CELL), "Snake");
    window.setFramerateLimit(60);

    Game game;
    sf::Clock clock;
    float timer = 0;

    while (window.isOpen())
    {
        timer += clock.restart().asSeconds();

        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::KeyPressed)
                handleKey(game, event.key.code);
        }

        if (timer > DELAY)
        {
            timer = 0;
            game.tick();
        }

        draw(window, game);
    }

    return 0;
}