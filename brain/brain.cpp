#include "brain.h"

std::vector<int> Brain::best_action(Game &game, int player){
	int st = game.state(player);
	double eps = 1e-9;
	std::vector<int> valid_move = game.get_valid_moves();
	std::vector<int> best;
	for(int i: valid_move){
		if(!best.size()){
			best.push_back(i);
			continue;
		}
		if(q_table[st][i] > q_table[st][best.back()] + eps){
			best.clear();
			best.push_back(i);
		}
		else if(abs(q_table[st][i] - q_table[st][best.back()]) < eps){
			best.push_back(i);
		}
	}
	return best;
}

void Brain::update_q(Transitions& t){
	int st = t.state, nxt_st = t.next_state, act = t.action, r = t.reward, nxt_act = t.next_action;
	q_table[st][act] = q_table[st][act] + alpha * (r + gamma * q_table[nxt_st][nxt_act] - q_table[st][act]);
};