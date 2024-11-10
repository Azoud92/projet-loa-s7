CC = g++ -Wall -std=c++11
CCO = $(CC) -c $< -o $@
OBJECTS = $(BUILD_DIR)/Position.o $(BUILD_DIR)/Piece.o $(BUILD_DIR)/PieceConcrete.o $(BUILD_DIR)/PieceOperateur.o $(BUILD_DIR)/OperateurDeplacement.o $(BUILD_DIR)/Plateau.o $(BUILD_DIR)/Main.o # Liste des objets intermédiaires
EXEC = game
BUILD_DIR = _build

SRC_DIR = src
MODEL_DIR = $(SRC_DIR)/model
HPP_DIR = hpp
CPP_DIR = cpp

all : $(BUILD_DIR) $(OBJECTS)
	$(CC) -o $(EXEC) $(OBJECTS)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/Position.o : $(MODEL_DIR)/$(CPP_DIR)/Position.cpp $(MODEL_DIR)/$(HPP_DIR)/Position.hpp
	$(CCO)

$(BUILD_DIR)/Piece.o : $(MODEL_DIR)/$(CPP_DIR)/Piece.cpp $(MODEL_DIR)/$(HPP_DIR)/Piece.hpp
	$(CCO)

$(BUILD_DIR)/PieceConcrete.o : $(MODEL_DIR)/$(CPP_DIR)/PieceConcrete.cpp $(MODEL_DIR)/$(HPP_DIR)/PieceConcrete.hpp
	$(CCO)

$(BUILD_DIR)/PieceOperateur.o : $(MODEL_DIR)/$(CPP_DIR)/PieceOperateur.cpp $(MODEL_DIR)/$(HPP_DIR)/PieceOperateur.hpp
	$(CCO)

$(BUILD_DIR)/OperateurDeplacement.o : $(MODEL_DIR)/$(CPP_DIR)/OperateurDeplacement.cpp $(MODEL_DIR)/$(HPP_DIR)/OperateurDeplacement.hpp
	$(CCO)

$(BUILD_DIR)/Plateau.o : $(MODEL_DIR)/$(CPP_DIR)/Plateau.cpp $(MODEL_DIR)/$(HPP_DIR)/Plateau.hpp
	$(CCO)

$(BUILD_DIR)/Main.o : Main.cpp
	$(CCO)

clean :
	rm -rf *.o $(BUILD_DIR) $(EXEC)