#include <iostream>
#include <ctime>
#include "game/game.h"
#include "agent/agent.h"
#include "brain/brain.h"

int main(){

    std::srand(std::time(0));
    Game game;
    Agent agent;
    Brain brain;
    
    for(int i=0; i<10000; i++){
        int player = 1;
        
        while(1){
            Transitions t;
            t.state = game.state(player);
            int act = agent.choose_action(game, brain, player);
            
            game.make_move(player, act);
            t.next_state = game.state(3 - player);
            t.action = act;
            t.next_action = agent.choose_best(game, brain, 3 - player);
            int result = game.check_finish();

            if(result){
                t.done = true;
                if(result!=3) t.reward = 1.0;
                brain.update_q(t);
                break;
            }

            brain.update_q(t);

            player = 3 - player;
        }
        if(i%500 == 0 && i && agent.epsilon >= 0.01) agent.epsilon *= 0.9999;
        game.reset();
    }

    return 0;
}