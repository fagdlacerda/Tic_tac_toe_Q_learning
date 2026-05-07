#pragma once
#include <vector>
#include <string>
using namespace std;

class Game{
    private:
    int board[9];

    public:
    Game();

    void printtable();
    int check_winner();
    bool validplay(int n);
    void make_move(int player, int n);
    bool is_draw();
    vector<int> get_valid_moves();
    vector<int> get_board_state();
    string string_state();
};