// Program za testiranje: zadatak 5
// Strukturu Position, enum Tile, klasu Map i funkciju print napisite iznad funkcije main.
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

struct Position {
    int x, y;
};

Position operator+(const Position& a, const Position& b) { return {a.x + b.x, a.y + b.y}; }
bool operator==(const Position& a, const Position& b) { return a.x == b.x && a.y == b.y; }

enum class Tile { Wall, Floor, Door };

class Map {
    int w, h;
    std::vector<Tile> tiles;

    std::size_t index(const Position& p) const {
        if (!contains(p))
            throw std::out_of_range("pozicija izvan mape");
        return static_cast<std::size_t>(p.y) * w + p.x;
    }

public:
    Map(const std::vector<std::string>& rows)
        : w(rows.empty() ? 0 : static_cast<int>(rows[0].size())),
          h(static_cast<int>(rows.size()))
    {
        for (const std::string& row : rows) {
            if (static_cast<int>(row.size()) != w)
                throw std::invalid_argument("retci mape nisu jednako dugi");
            for (char c : row) {
                switch (c) {
                case '#': tiles.push_back(Tile::Wall);  break;
                case '.': tiles.push_back(Tile::Floor); break;
                case 'D': tiles.push_back(Tile::Door);  break;
                default:
                    throw std::invalid_argument("nepoznat znak u mapi");
                }
            }
        }
    }

    int width() const { return w; }
    int height() const { return h; }

    bool contains(const Position& p) const {
        return p.x >= 0 && p.x < w && p.y >= 0 && p.y < h;
    }

    Tile at(const Position& p) const { return tiles[index(p)]; }
    void set(const Position& p, Tile t) { tiles[index(p)] = t; }

    bool is_walkable(const Position& p) const {
        return contains(p) && at(p) != Tile::Wall;
    }
};

void print(const Map& map, const Position& player)
{
    for (int y = 0; y < map.height(); ++y) {
        for (int x = 0; x < map.width(); ++x) {
            Position p{x, y};
            if (p == player) {
                std::cout << '@';
                continue;
            }
            switch (map.at(p)) {
            case Tile::Wall:  std::cout << '#'; break;
            case Tile::Floor: std::cout << '.'; break;
            case Tile::Door:  std::cout << 'D'; break;
            }
        }
        std::cout << '\n';
    }
}

int main() {
    Map map({
        "#######",
        "#.....#",
        "#.###.D",
        "#.....#",
        "#######"
    });

    const Position up{0, -1}, down{0, 1}, left{-1, 0}, right{1, 0};
    Position player{1, 1};
    print(map, player);

    // igrac pokusa napraviti ove korake; u zid ne moze
    std::vector<Position> moves = {up, left, down, down, right, right, right, right, up, right};
    for (Position m : moves) {
        Position next = player + m;
        if (map.is_walkable(next))
            player = next;
    }
    std::cout << "igrac je na (" << player.x << ", " << player.y << ")\n";

    map.set({3, 2}, Tile::Floor);        // srusen zid u sredini
    print(map, player);

    try {
        map.set({7, 2}, Tile::Floor);
    }
    catch (const std::out_of_range& e) {
        std::cout << "greska: " << e.what() << '\n';
    }

    try {
        Map bad({"####", "#..", "####"});
    }
    catch (const std::invalid_argument& e) {
        std::cout << "greska: " << e.what() << '\n';
    }
}

/* Ocekivani ispis:
#######
#@....#
#.###.D
#.....#
#######
igrac je na (6, 2)
#######
#.....#
#.#.#.@
#.....#
#######
greska: pozicija izvan mape
greska: retci mape nisu jednako dugi
*/
