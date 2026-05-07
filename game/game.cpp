#include <iostream>
#include "game.h"
using namespace std;

Game::Game(){
    for(int i=0; i<9; i++){
        board[i] = 0;
    }
}

vector<int> Game::get_board_state(){
    vector<int> state;
    for(int i=0; i<9; i++){
        state.push_back(board[i]);
    }
    return state;
}

void Game::printtable(){
    for(int i=0; i<3; i++) {
        for(int j=0; j<3; j++){
            cout << (board[i*3+j] == 1 ? 'X' : board[i*3+j] == 2 ? 'O' : '#') << ' ';
        }
        cout<<'\n';
    }
}

int Game::check_winner(){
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

    return 0;
}

bool Game::validplay(int n){
    return (n>=0 && n<9 && board[n] == 0);
}

vector<int> Game::get_valid_moves(){
    vector<int> valid_moves;
    for(int i=0; i<9; i++){
        if(board[i] == 0) valid_moves.push_back(i);
    }
    return valid_moves;
}

bool Game::is_draw(){
    for(int i=0; i<9; i++){
        if(board[i] == 0) return 0;
    }
    return 1;
}

void Game::make_move(int player, int n){

    if(player == 1){
        board[n] = 1;
    }
    else{
        board[n] = 2;
    }
}

string Game::string_state(){
    string state = "";
    for(int i=0; i<9; i++){
        state += to_string(board[i]);
    }
    return state;
}