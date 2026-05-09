#pragma once
#include "../game/game.h"
#include "../brain/brain.h"

struct Transitions{
    int state, action, next_state, next_action;
    bool done;
    double reward;
    Transitions(): reward(0.0), done(false) {}
};

class Agent{

    public:
        double epsilon;
        Agent(): epsilon(1.0) {}
        int choose_action(Game& game, Brain& brain, int player);
        int choose_best(Game& game, Brain& brain, int player);
        int move(std::vector<int>);
};