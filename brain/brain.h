#pragma once
#include <vector>
#include <string>
#include "../game/game.h"
#include "../agent/agent.h"

class Brain{
    private:
        std::vector<std::vector<double>> q_table;
        
    public:
        Brain(): q_table(39366, std::vector<double>(9, 0.0)) {}
        std::vector<int> best_action(Game &game, int player);
        void update_q(Transitions &t);
        double alpha = 0.1, gamma = 0.9;
};