CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17

# Fontes e Objetos
COMMON_SRC = game/game.cpp agent/agent.cpp brain/brain.cpp
COMMON_OBJ = game/game.o agent/agent.o brain/brain.o

# Alvos
all: treino jogar

# Regra para o executável de treino
treino: main.o $(COMMON_OBJ)
	$(CXX) $(CXXFLAGS) main.o $(COMMON_OBJ) -o treino

# Regra para o executável de jogar
jogar: jogar.o $(COMMON_OBJ)
	$(CXX) $(CXXFLAGS) jogar.o $(COMMON_OBJ) -o jogar

# Regra genérica para compilar .cpp em .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Comandos para rodar
train: treino
	./treino

run: jogar
	./jogar

clean:
	rm -f *.o game/*.o agent/*.o brain/*.o treino jogar