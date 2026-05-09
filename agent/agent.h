#pragma once
#include "../game/game.h"
#include "../brain/brain.h"

class Agent{

    public:
    double epsilon;
    Agent(): epsilon(1.0) {}
    int choose_action(Game& game, Brain& brain, int player);
    int choose_best(Game& game, Brain& brain, int player);
    int move(std::vector<int>);
};