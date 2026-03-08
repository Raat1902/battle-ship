#include "BattleshipGame.hpp"

#include <iostream>

int main() {
    GameConfig config;
    BattleshipGame game(config);
    game.run(std::cin, std::cout);
    return 0;
}