#include <iostream>
#include "game.h"

Game::Game(){
    for(int i=0; i<9; i++){
        board[i] = 0;
    }
}

void Game::print_table(){
    for(int i=0; i<3; i++) {
        for(int j=0; j<3; j++){
            std::cout << (board[i*3+j] == 1 ? 'X' : board[i*3+j] == 2 ? 'O' : '#') << ' ';
        }
        std::cout<<'\n';
    }
}

int Game::check_finish(){
    /*
    return 0 if game not finished
    return 1 if player 1 wins
    return 2 if player 2 wins
    return 3 if draw
    */
    for(int i=0; i<3; i++) {
        int ff = 0, ss = 0;
        for(int j=0; j<3; j++){
            if(board[j*3+i] == 1) ff++;
            else if(board[j*3+i] == 2) ss++;
        }
        if(ff==3){
            return 1;
        }
        if(ss==3) {
            return 2;
        }
    }

    for(int i=0; i<3; i++) {
        int ff = 0, ss = 0;
        for(int j=0; j<3; j++){
            if(board[i*3+j] == 1) ff++;
            else if(board[i*3+j] == 2) ss++;
        }
        if(ff==3){
            return 1;
        }
        if(ss==3) {
            return 2;
        }
    }

    if(board[4] == 1){
        if(board[0] == board[4] && board[4] == board[8]){
            return 1;
        }
        if(board[2] == board[4] && board[4] == board[6]){
            return 1;   
        }
    }

    if(board[4] == 2){
        if(board[0] == board[4] && board[4] == board[8]){
            return 2;
        }
        if(board[2] == board[4] && board[4] == board[6]){
            return 2;
        }
    }

    for(int i=0; i<9; i++){
        if(board[i] == 0) return 3; // Draw
    }

    return 0; // Game not finished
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

void Game::make_move(int player){
    std::vector<int> valid_moves = get_valid_moves();
    int n = 
    if(player == 1){
        board[n] = 1;
    }
    else{
        board[n] = 2;
    }
}

std::string Game::state(){
    std::string state = "";
    for(int i=0; i<9; i++){
        state += std::to_string(board[i]);
    }
    return state;
}