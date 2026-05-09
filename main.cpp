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
    brain.load("brain/knowledge.txt");
    
    int w1=0, w2=0, d=0;

    // agent.epsilon = 0.0;
    
    for(int i=0; i<=1000000; i++){
        int player = 1;
        game.reset();
        
        while(1){
            Transitions t;
            // if(player == 1){
            //     agent.epsilon = 0.0005;
            // }
            // else agent.epsilon = 0.0;
            t.state = game.state(player);
            int act = agent.choose_action(game, brain, player);
            t.action = act;
            
            game.make_move(player, act);
            t.next_state = game.state(3 - player);

            int result = game.check_finish();
            
            if(result){
                t.done = true;
                if(result!=3) {
                    t.reward = 1.0;
                }
                else t.reward = -0.13;
                brain.update_q(t);
                result == 1 ? w1++ : result == 2 ? w2++ : d++;
                break;
            }

            t.next_action = agent.choose_best(game, brain, 3 - player);

            brain.update_q(t);

            player = 3 - player;
        }
        if(agent.epsilon >= 0.05) agent.epsilon *= 0.99999;//0.99999 com 1kk de rodadas
        if(i%1000 == 0 && i) {
            std::cout<<"Rodada: "<<i<<" Player 1: "<<w1<<" Player 2: "<<w2<<" Draw: "<<d<<'\n';
            std::cout<<"Epsilon: "<<agent.epsilon<<'\n';
            w1 = w2 = d = 0;
        }
    }

    brain.save("brain/knowledge.txt");

    return 0;
}