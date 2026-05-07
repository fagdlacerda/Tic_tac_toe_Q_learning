#include <iostream>
#include <vector>
#include "game/game.h"
#include "agent/agent.h"
using namespace std;

int main(){

    srand(time(0));
    Game game;
    Agent agent1, agent2;
    Brain brain;
    

    for(int i=0; i<1000000; i++){
        game = Game();
        agent1.state_action_history.clear();
        agent2.state_action_history.clear();
        int player = 1;

        while(1){
            int move;
            if(player == 1){
                move = agent1.choose_move(game, brain);
            } else {
                move = agent2.choose_move(game, brain);
            }
            if(player == 1){
                agent1.state_action_history.push_back({game.string_state(), move});
            } else {
                agent2.state_action_history.push_back({game.string_state(), move});
            }
            game.make_move(player, move);
            int winner = game.check_winner();
            if(winner || game.is_draw()){
                if(winner == 1) {
                    brain.update_q_table(agent1, 1.0); 
                    brain.update_q_table(agent2, -1.0);
                } else if(winner == 2) {
                    brain.update_q_table(agent1, -1.0);
                    brain.update_q_table(agent2, 1.0); 
                } else {
                    brain.update_q_table(agent1, 0.2); 
                    brain.update_q_table(agent2, 0.2);
                }
                break;
            }
            player = player == 1 ? 2 : 1;
        }
    }

    brain.save_to_file("brain/knowledge.txt");

    return 0;
}