#include <iostream>
#include "game.h"

void Game::print_table(){
    for(int i=0; i<3; i++) {
        for(int j=0; j<3; j++){
            std::cout << (board[i*3+j] == 1 ? 'X' : board[i*3+j] == 2 ? 'O' : '#') << ' ';
        }
        std::cout<<'\n';
    }
}

int Game::check_finish(){
    for(int i=0; i<3; i++){
        if(col[i] == 3) return 1;
        if(col[i] == -3) return 2;
        if(row[i] == 3) return 1;
        if(row[i] == -3) return 2;
    }
    if(board[0] == board[4] && board[4] == board[8] && board[4]) return board[4];
    if(board[2] == board[4] && board[4] == board[6] && board[4]) return board[4];
    if(play == 9) return 3;
    return 0;
}

bool Game::valid_play(int n){
    return (n>=0 && n<9 && board[n] == 0);
}

std::vector<int> Game::get_valid_moves(){
    std::vector<int> valid_moves;
    for(int i=0; i<9; i++){
        if(board[i] == 0) valid_moves.push_back(i);
    }
    return valid_moves;
}

void Game::make_move(int player, int n){
    if(player == 1){
        board[n] = 1;
        col[n%3]++;
        row[n/3]++;
    }
    else{
        board[n] = 2;
        col[n%3]--;
        row[n/3]--;
    }
    play++;
}

int Game::state(int player){
    int tmp = 0;
    int aux = 1;
    for(int i=0; i<9; i++){
        tmp += aux * board[i];
        aux *= 3;
    }
    if(player == 2) tmp += 19683;
    return tmp;
}

void Game::reset(){
    col.assign(3, 0);
    row.assign(3, 0);
    board.assign(9, 0);
    play = 0;
}