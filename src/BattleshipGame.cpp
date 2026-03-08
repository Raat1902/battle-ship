#include "BattleshipGame.hpp"

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <sstream>

BattleshipGame::BattleshipGame(GameConfig config, std::uint32_t seed)
    : config_(config), rng_(seed) {
    if (config_.boardSize <= 0) throw std::invalid_argument("boardSize must be > 0");
    if (config_.shipCount <= 0) throw std::invalid_argument("shipCount must be > 0");
    if (config_.turns <= 0) throw std::invalid_argument("turns must be > 0");
    if (config_.shipCount > config_.boardSize * config_.boardSize) {
        throw std::invalid_argument("shipCount too large for board");
    }
    reset();
}

void BattleshipGame::run(std::istream& in, std::ostream& out) {
    printIntro(out);

    while (turnsLeft_ > 0 && hits_ < config_.shipCount) {
        printBoard(out);

        Coord shot{};
        InputStatus status = readShot(in, out, shot);
        if (status == InputStatus::Quit) {
            out << "\nGoodbye!\n";
            return;
        }
        if (status == InputStatus::Eof) {
            out << "\nInput ended.\n";
            return;
        }

        if (!inBounds(shot)) {
            out << "Out of bounds. Enter values from 0 to " << (config_.boardSize - 1) << ".\n";
            continue;
        }
        if (alreadyTried(shot)) {
            out << "Already fired there. Try a different coordinate.\n";
            continue;
        }

        applyShot(out, shot);
        turnsLeft_--;
        out << "Turns left: " << turnsLeft_ << "\n";
    }

    out << "\nFinal board:\n";
    printBoard(out);

    if (hits_ == config_.shipCount) {
        out << "You sunk all ships! You win!\n";
    } else {
        out << "Game over. You ran out of turns.\n";
        out << "Ship locations were:\n";
        for (const auto& s : ships_) {
            out << "- (" << s.r << ", " << s.c << ")\n";
        }
    }
}

void BattleshipGame::reset() {
    board_.assign(config_.boardSize, std::vector<char>(config_.boardSize, '.'));
    ships_.clear();
    turnsLeft_ = config_.turns;
    hits_ = 0;
    placeShips();
}

void BattleshipGame::placeShips() {
    std::uniform_int_distribution<int> dist(0, config_.boardSize - 1);

    while (static_cast<int>(ships_.size()) < config_.shipCount) {
        Coord candidate{dist(rng_), dist(rng_)};

        auto overlap = std::any_of(ships_.begin(), ships_.end(), [&](const Coord& s) {
            return s.r == candidate.r && s.c == candidate.c;
        });

        if (!overlap) ships_.push_back(candidate);
    }
}

void BattleshipGame::printIntro(std::ostream& out) const {
    out << "=== Battleship (C++) ===\n";
    out << "Board: " << config_.boardSize << "x" << config_.boardSize
        << " | Ships: " << config_.shipCount
        << " | Turns: " << config_.turns << "\n";
    out << "Legend: . = unknown, X = hit, O = miss\n";
    out << "Type coordinates as: row col  (example: 2 3)\n";
    out << "Type 'q' to quit.\n\n";
}

void BattleshipGame::printBoard(std::ostream& out) const {
    out << "  ";
    for (int c = 0; c < config_.boardSize; ++c) out << c << ' ';
    out << "\n";

    for (int r = 0; r < config_.boardSize; ++r) {
        out << r << ' ';
        for (int c = 0; c < config_.boardSize; ++c) {
            out << board_[r][c] << ' ';
        }
        out << "\n";
    }
}

bool BattleshipGame::inBounds(const Coord& p) const {
    return p.r >= 0 && p.r < config_.boardSize && p.c >= 0 && p.c < config_.boardSize;
}

bool BattleshipGame::alreadyTried(const Coord& p) const {
    char cell = board_[p.r][p.c];
    return cell == 'X' || cell == 'O';
}

bool BattleshipGame::isShipAt(const Coord& p) const {
    return std::any_of(ships_.begin(), ships_.end(), [&](const Coord& s) {
        return s.r == p.r && s.c == p.c;
    });
}

BattleshipGame::InputStatus BattleshipGame::readShot(std::istream& in, std::ostream& out, Coord& shot) const {
    while (true) {
        out << "Enter row and column (or 'q'): ";
        std::string line;
        if (!std::getline(in, line)) return InputStatus::Eof;

        auto trim = [](std::string& s) {
            while (!s.empty() && std::isspace(static_cast<unsigned char>(s.front()))) s.erase(s.begin());
            while (!s.empty() && std::isspace(static_cast<unsigned char>(s.back()))) s.pop_back();
        };
        trim(line);

        std::string lower = line;
        std::transform(lower.begin(), lower.end(), lower.begin(), [](unsigned char ch) {
            return static_cast<char>(std::tolower(ch));
        });
        if (lower == "q" || lower == "quit") return InputStatus::Quit;

        if (parseShotLine(line, shot)) return InputStatus::Ok;

        out << "Invalid input. Example: 2 3\n";
    }
}

bool BattleshipGame::parseShotLine(const std::string& line, Coord& shot) const {
    std::istringstream iss(line);
    int r, c;
    if (!(iss >> r >> c)) return false;

    std::string extra;
    if (iss >> extra) return false;

    shot = Coord{r, c};
    return true;
}

void BattleshipGame::applyShot(std::ostream& out, const Coord& shot) {
    if (isShipAt(shot)) {
        board_[shot.r][shot.c] = 'X';
        hits_++;
        out << "Hit!\n";
    } else {
        board_[shot.r][shot.c] = 'O';
        out << "Miss.\n";
    }
}