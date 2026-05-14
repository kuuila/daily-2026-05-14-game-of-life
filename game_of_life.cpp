/**
 * 🦋 Game of Life — Conway's Cellular Automaton
 * 
 * "Simple rules, infinite complexity."
 * A single alive cell can transform the entire grid.
 * 
 * Build: g++ -O2 -std=c++17 -o gol game_of_life.cpp -lsfml-graphics -lsfml-window -lsfml-system
 */

#include <SFML/Graphics.hpp>
#include <vector>
#include <random>
#include <cstdint>

constexpr int W = 800;
constexpr int H = 600;
constexpr int CELL = 4;
constexpr int COLS = W / CELL;
constexpr int ROWS = H / CELL;

static sf::Color palette(int age) {
    if (age == 0) return {10, 10, 20};
    if (age == 1) return {0, 100, 80};
    if (age == 2) return {0, 180, 120};
    if (age <= 4) return {100, 220, 80};
    if (age <= 8) return {200, 240, 60};
    return {255, 255, 200};
}

int main() {
    sf::RenderWindow win(sf::VideoMode(W, H), "🦋 Game of Life");
    win.setFramerateLimit(30);

    std::vector<uint8_t> grid(COLS * ROWS, 0);
    std::vector<uint8_t> next(COLS * ROWS, 0);
    std::vector<int> age(COLS * ROWS, 0);

    std::mt19937 rng(42);
    for (int i = 0; i < COLS * ROWS; ++i)
        if (rng() % 5 == 0) grid[i] = 1;

    sf::VertexArray va(sf::Quads, COLS * ROWS * 4);
    auto idx = [&](int x, int y) {
        return ((y + ROWS) % ROWS) * COLS + ((x + COLS) % COLS);
    };

    int generation = 0;
    sf::Font font;
    font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf");

    while (win.isOpen()) {
        sf::Event ev;
        while (win.pollEvent(ev)) {
            if (ev.type == sf::Event::Closed) win.close();
            if (ev.type == sf::Event::KeyPressed) {
                if (ev.key.code == sf::Keyboard::Space) {
                    for (int i = 0; i < COLS * ROWS; ++i) {
                        grid[i] = rng() % 5 == 0 ? 1 : 0;
                        age[i] = 0;
                    }
                    generation = 0;
                }
                if (ev.key.code == sf::Keyboard::R) {
                    std::fill(grid.begin(), grid.end(), 0);
                    std::fill(age.begin(), age.end(), 0);
                    generation = 0;
                }
            }
        }

        for (int y = 0; y < ROWS; ++y) {
            for (int x = 0; x < COLS; ++x) {
                int neighbors = 0;
                for (int dy = -1; dy <= 1; ++dy)
                    for (int dx = -1; dx <= 1; ++dx)
                        if (!(dx == 0 && dy == 0))
                            neighbors += grid[idx(x+dx, y+dy)];
                int i = idx(x, y);
                if (grid[i] == 1) {
                    next[i] = (neighbors == 2 || neighbors == 3) ? 1 : 0;
                } else {
                    next[i] = (neighbors == 3) ? 1 : 0;
                }
                if (next[i] == 1) age[i]++; else age[i] = 0;
            }
        }
        grid.swap(next);

        for (int y = 0; y < ROWS; ++y) {
            for (int x = 0; x < COLS; ++x) {
                int i = y * COLS + x;
                sf::Color c = palette(age[i]);
                float px = x * CELL, py = y * CELL;
                int vi = i * 4;
                va[vi+0].position = {px, py};
                va[vi+1].position = {px+CELL-1, py};
                va[vi+2].position = {px+CELL-1, py+CELL-1};
                va[vi+3].position = {px, py+CELL-1};
                for (int j=0;j<4;j++) va[vi+j].color = c;
            }
        }

        win.clear();
        win.draw(va);

        sf::Text txt;
        txt.setFont(font);
        txt.setString("Gen: " + std::to_string(generation) + " | SPACE=reset | R=clear");
        txt.setCharacterSize(14);
        txt.setPosition(8, 8);
        txt.setFillColor({200, 200, 200});
        win.draw(txt);
        win.display();

        ++generation;
    }
    return 0;
}