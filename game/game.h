#pragma once
#include <vector>
#include <string>

class Game{
    private:
    int board[9];

    public:
    Game();

    void print_table();
    int check_winner();
    bool validplay(int n);
    std::vector<int> get_valid_moves();
    bool is_draw();
    void make_move(int player, int n);
    std::string string_state();
};