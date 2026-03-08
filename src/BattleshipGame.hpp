#pragma once

#include <istream>
#include <random>
#include <string>
#include <vector>

struct GameConfig {
    int boardSize = 5;
    int shipCount = 3;
    int turns = 10;
};

class BattleshipGame {
public:
    explicit BattleshipGame(GameConfig config, std::uint32_t seed = std::random_device{}());

    void run(std::istream& in, std::ostream& out);

private:
    struct Coord {
        int r{};
        int c{};
    };

    enum class InputStatus {
        Ok,
        Quit,
        Eof
    };

    GameConfig config_;
    std::mt19937 rng_;

    std::vector<std::vector<char>> board_;
    std::vector<Coord> ships_;
    int turnsLeft_{};
    int hits_{};

    void reset();
    void placeShips();

    void printIntro(std::ostream& out) const;
    void printBoard(std::ostream& out) const;

    bool inBounds(const Coord& p) const;
    bool alreadyTried(const Coord& p) const;
    bool isShipAt(const Coord& p) const;

    InputStatus readShot(std::istream& in, std::ostream& out, Coord& shot) const;
    bool parseShotLine(const std::string& line, Coord& shot) const;

    void applyShot(std::ostream& out, const Coord& shot);
};