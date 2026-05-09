#include "brain.h"
#include <string>
#include <fstream>
#include <sstream>
#include <cmath>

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
		else if(std::abs(q_table[st][i] - q_table[st][best.back()]) < eps){
			best.push_back(i);
		}
	}
	return best;
}

void Brain::update_q(Transitions& t){
	int st = t.state, nxt_st = t.next_state;
	int act = t.action, nxt_act = t.next_action;
	double r = t.reward;
	if(t.done){
		q_table[st][act] = q_table[st][act] + alpha * (r - q_table[st][act]);
		return;
	}
	q_table[st][act] = q_table[st][act] + alpha * 
	(r - gamma * q_table[nxt_st][nxt_act] - q_table[st][act]);
};

void Brain::save(const std::string filename){
	std::ofstream file(filename);
	for(int i=0; i<(int)q_table.size(); i++){
		for(double val: q_table[i]){
			file << val << ' ';
		}
		file << '\n';
	}
	file.close();
}

bool Brain::load(const std::string filename){
	std::ifstream file(filename);
	if(!file.is_open()) return 0;
	std::string st = "";
	int i=0;
	
	while(getline(file, st)){
		std::stringstream line(st); 
		double a;
		int j=0; 
		while(line >> a){ 
			q_table[i][j++] = a;
		}
		i++;
	}
	
	file.close();
	return true;
}