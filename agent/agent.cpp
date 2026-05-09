#include "agent.h"
#include <cstdlib>
#include <ctime>

int Agent::choose_action(Game &game, Brain &brain, int player) {
    double play = rand() / (double)RAND_MAX;
    std::vector<int> valid_plays = game.get_valid_moves();
    if(play <= epsilon) return move(valid_plays);
    valid_plays = brain.best_action(game, player);
    return move(valid_plays);
}

int Agent::move(std::vector<int> valid_plays){
    int idx = rand();
    idx %= valid_plays.size();
    return valid_plays[idx];
}

int Agent::choose_best(Game &game, Brain &brain, int player){
    std::vector<int> valid_plays = game.get_valid_moves();
    valid_plays = brain.best_action(game, player);
    return move(valid_plays);
}