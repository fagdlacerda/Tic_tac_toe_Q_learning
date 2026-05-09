#pragma once
#include <vector>
#include <string>

class Game{
    private:
        std::vector<int> col, row, board;
        int play;
        
        
    public:
        Game(): play(0), col(3, 0), row(3, 0), board(9, 0) {}
        
        void print_table();
        int check_finish();
        bool valid_play(int n);
        std::vector<int> get_valid_moves();
        void make_move(int player, int n);
        int state(int player);
        void reset();
};