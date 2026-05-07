#include "agent.h"
#include <cstdlib>
#include <ctime>

void Agent::randomMove(Game &game, int player) {
    std::vector<int> valid_moves = game.get_valid_moves();
    int random_index = rand() % valid_moves.size();
    game.make_move(player, valid_moves[random_index]);
}