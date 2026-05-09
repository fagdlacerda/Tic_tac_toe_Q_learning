#include <cstdlib>
#include <ctime>
#include <iostream>
#include "agent/agent.h"
#include "brain/brain.h"
#include "game/game.h"

int main(){
    std::srand(std::time(0));

    Game game;
    Brain brain;
    Agent agent;

    if(!brain.load("brain/knowledge.txt")){
        std::cout << "Nao consegui carregar brain/knowledge.txt\n";
        return 1;
    }

    int human = 1;
    std::cout << "Voce quer jogar como 1 (X) ou 2 (O)? ";
    std::cin >> human;

    if(human != 1 && human != 2){
        std::cout << "Opcao invalida.\n";
        return 1;
    }

    int difficulty = 5;
    std::cout << "\nEscolha a dificuldade:\n";
    std::cout << "1 - Muito facil\n";
    std::cout << "2 - Facil\n";
    std::cout << "3 - Medio\n";
    std::cout << "4 - Dificil\n";
    std::cout << "5 - Impossivel\n";
    std::cout << "Opcao: ";
    std::cin >> difficulty;

    if(difficulty == 1) agent.epsilon = 1.0;
    else if(difficulty == 2) agent.epsilon = 0.6;
    else if(difficulty == 3) agent.epsilon = 0.3;
    else if(difficulty == 4) agent.epsilon = 0.1;
    else if(difficulty == 5) agent.epsilon = 0.0;
    else{
        std::cout << "Opcao invalida.\n";
        return 1;
    }

    int ai = 3 - human;
    int player = 1;

    while(true){
        game.print_table();
        std::cout << '\n';

        if(player == human){
            int move;
            std::cout << "Sua jogada (0 a 8): ";
            std::cin >> move;

            while(!game.valid_play(move)){
                std::cout << "Jogada invalida. Escolha outra (0 a 8): ";
                std::cin >> move;
            }

            game.make_move(player, move);
        }
        else{
            int move = agent.choose_action(game, brain, ai);
            std::cout << "IA jogou: " << move << "\n";
            game.make_move(player, move);
        }

        int result = game.check_finish();
        if(result){
            game.print_table();
            std::cout << '\n';

            if(result == 3){
                std::cout << "Empate.\n";
            }
            else if(result == human){
                std::cout << "Voce venceu.\n";
            }
            else{
                std::cout << "IA venceu.\n";
            }

            break;
        }

        player = 3 - player;
    }

    return 0;
}
