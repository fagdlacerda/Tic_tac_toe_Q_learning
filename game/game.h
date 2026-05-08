#pragma once
#include <vector>
#include <string>
#include "../agent/agent.h"

class Game{
    private:
        int board[9];

    public:
        Game();

        void print_table();
        int check_finish();
        bool valid_play(int n);
        std::vector<int> get_valid_moves();
        bool is_draw();
        void make_move(Agent& agent);
        std::string state();
};