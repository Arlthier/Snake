#include <SFML/Graphics.hpp>
#include <time.h>
#include <cstdlib>

using namespace sf;

int N = 30, M = 20;
int size = 16;
int w = size * N;
int h = size * M;

int num = 4;
int dir = 0;

struct Snake
{
    int x, y;
} s[100];

struct Fruit
{
    int x, y;
} f;

void Tick()
{
    for (int i = num - 1; i > 0; i--)
    {
        s[i].x = s[i - 1].x;
        s[i].y = s[i - 1].y;
    }

    if (dir == 0)
        s[0].y += 1;

    if (dir == 1)
        s[0].x -= 1;

    if (dir == 2)
        s[0].x += 1;

    if (dir == 3)
        s[0].y -= 1;

    if (s[0].x >= N)
        s[0].x = 0;

    if (s[0].x < 0)
        s[0].x = N - 1;

    if (s[0].y >= M)
        s[0].y = 0;

    if (s[0].y < 0)
        s[0].y = M - 1;

    if (s[0].x == f.x && s[0].y == f.y)
    {
        if (num < 100)
            num++;

        f.x = rand() % N;
        f.y = rand() % M;
    }

    for (int i = 1; i < num; i++)
    {
        if (s[0].x == s[i].x && s[0].y == s[i].y)
        {
            num = i;
            break;
        }
    }
}

int main()
{
    srand(time(0));

    RenderWindow window(VideoMode(w, h), "Snake");

    for (int i = 0; i < num; i++)
    {
        s[i].x = 10 - i;
        s[i].y = 10;
    }

    f.x = rand() % N;
    f.y = rand() % M;

    Clock clock;
    float timer = 0;
    float delay = 0.1f;

    while (window.isOpen())
    {
        float elapsed = clock.restart().asSeconds();
        timer += elapsed;

        Event event;

        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();
        }

        if (Keyboard::isKeyPressed(Keyboard::Up) && dir != 0)
            dir = 3;

        if (Keyboard::isKeyPressed(Keyboard::Left) && dir != 2)
            dir = 1;

        if (Keyboard::isKeyPressed(Keyboard::Right) && dir != 1)
            dir = 2;

        if (Keyboard::isKeyPressed(Keyboard::Down) && dir != 3)
            dir = 0;

        if (timer > delay)
        {
            timer = 0;
            Tick();
        }

        window.clear();

        RectangleShape rectangle(Vector2f(size, size));

        for (int i = 0; i < num; i++)
        {
            rectangle.setPosition(
                s[i].x * size,
                s[i].y * size
            );

            window.draw(rectangle);
        }

        rectangle.setPosition(
            f.x * size,
            f.y * size
        );

        window.draw(rectangle);

        window.display();
    }

    return 0;
}