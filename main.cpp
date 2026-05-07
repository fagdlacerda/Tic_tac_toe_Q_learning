#include <iostream>
#include <ctime>
#include "game/game.h"
#include "agent/agent.h"

int main(){

    std::srand(std::time(0));
    int player = 1;
    Game game;
    Agent agent1, agent2;

    while(!game.is_draw()){
        game.print_table();

        if(player == 1){
            agent1.randomMove(game, player);
        } else {
            agent2.randomMove(game, player);
        }
        
        int winner = game.check_winner();
        
        std::cout<<'\n';
        
        if(winner){
            game.print_table();
            std::cout<<"Player "<<winner<<" wins!\n";
            break;
        }
        player = 3 - player;
    }
   
    return 0;
}