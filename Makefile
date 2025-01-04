CC = g++ -Wall -Wunused -std=c++11
CCO = $(CC) -c $< -o $@
OBJECTS = $(BUILD_DIR)/Position.o $(BUILD_DIR)/Observable.o $(BUILD_DIR)/Piece.o $(BUILD_DIR)/PieceConcrete.o $(BUILD_DIR)/PieceOperateur.o $(BUILD_DIR)/OperateurDeplacement.o $(BUILD_DIR)/OperateurRotation.o $(BUILD_DIR)/OperateurSymetrie.o $(BUILD_DIR)/Plateau.o $(BUILD_DIR)/GameUI.o $(BUILD_DIR)/GameView.o $(BUILD_DIR)/GameController.o $(BUILD_DIR)/LevelModel.o $(BUILD_DIR)/LevelView.o $(BUILD_DIR)/LevelController.o $(BUILD_DIR)/LevelManager.o $(BUILD_DIR)/MenuModel.o $(BUILD_DIR)/MenuView.o $(BUILD_DIR)/MenuController.o $(BUILD_DIR)/Main.o # Liste des objets intermédiaires
EXEC = game
BUILD_DIR = _build

SRC_DIR = src
GAME_DIR = $(SRC_DIR)/game
MODEL_DIR = $(GAME_DIR)/model
VIEW_DIR = $(GAME_DIR)/view
CONTROLLER_DIR = $(GAME_DIR)/controller
HPP_DIR = hpp
CPP_DIR = cpp
UTILS_DIR = $(SRC_DIR)/utils
HOME_DIR = $(SRC_DIR)/home
HOME_MODEL_DIR = $(HOME_DIR)/model
HOME_VIEW_DIR = $(HOME_DIR)/view
HOME_CONTROLLER_DIR = $(HOME_DIR)/controller

SFML_LIBS = -lsfml-graphics -lsfml-window -lsfml-system

all : $(BUILD_DIR) $(OBJECTS)
	$(CC) -o $(EXEC) $(OBJECTS) $(SFML_LIBS)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/Position.o : $(MODEL_DIR)/$(CPP_DIR)/Position.cpp $(MODEL_DIR)/$(HPP_DIR)/Position.hpp
	$(CCO)

$(BUILD_DIR)/Observable.o : $(UTILS_DIR)/$(CPP_DIR)/Observable.cpp $(UTILS_DIR)/$(HPP_DIR)/Observable.hpp
	$(CCO)

$(BUILD_DIR)/Piece.o : $(MODEL_DIR)/$(CPP_DIR)/Piece.cpp $(MODEL_DIR)/$(HPP_DIR)/Piece.hpp
	$(CCO)

$(BUILD_DIR)/PieceConcrete.o : $(MODEL_DIR)/$(CPP_DIR)/PieceConcrete.cpp $(MODEL_DIR)/$(HPP_DIR)/PieceConcrete.hpp
	$(CCO)

$(BUILD_DIR)/PieceOperateur.o : $(MODEL_DIR)/$(CPP_DIR)/PieceOperateur.cpp $(MODEL_DIR)/$(HPP_DIR)/PieceOperateur.hpp
	$(CCO)

$(BUILD_DIR)/OperateurDeplacement.o : $(MODEL_DIR)/$(CPP_DIR)/OperateurDeplacement.cpp $(MODEL_DIR)/$(HPP_DIR)/OperateurDeplacement.hpp
	$(CCO)

$(BUILD_DIR)/OperateurRotation.o : $(MODEL_DIR)/$(CPP_DIR)/OperateurRotation.cpp $(MODEL_DIR)/$(HPP_DIR)/OperateurRotation.hpp
	$(CCO)

$(BUILD_DIR)/OperateurSymetrie.o : $(MODEL_DIR)/$(CPP_DIR)/OperateurSymetrie.cpp $(MODEL_DIR)/$(HPP_DIR)/OperateurSymetrie.hpp
	$(CCO)

$(BUILD_DIR)/Plateau.o : $(MODEL_DIR)/$(CPP_DIR)/Plateau.cpp $(MODEL_DIR)/$(HPP_DIR)/Plateau.hpp
	$(CCO)

$(BUILD_DIR)/GameUI.o : $(VIEW_DIR)/$(CPP_DIR)/GameUI.cpp $(VIEW_DIR)/$(HPP_DIR)/GameUI.hpp
	$(CCO)

$(BUILD_DIR)/GameView.o : $(VIEW_DIR)/$(CPP_DIR)/GameView.cpp $(VIEW_DIR)/$(HPP_DIR)/GameView.hpp
	$(CCO)

$(BUILD_DIR)/GameController.o : $(CONTROLLER_DIR)/$(CPP_DIR)/GameController.cpp $(CONTROLLER_DIR)/$(HPP_DIR)/GameController.hpp
	$(CCO)

$(BUILD_DIR)/LevelModel.o : $(HOME_MODEL_DIR)/$(CPP_DIR)/LevelModel.cpp $(HOME_MODEL_DIR)/$(HPP_DIR)/LevelModel.hpp
	$(CCO)

$(BUILD_DIR)/LevelView.o : $(HOME_VIEW_DIR)/$(CPP_DIR)/LevelView.cpp $(HOME_VIEW_DIR)/$(HPP_DIR)/LevelView.hpp
	$(CCO)

$(BUILD_DIR)/LevelController.o : $(HOME_CONTROLLER_DIR)/$(CPP_DIR)/LevelController.cpp $(HOME_CONTROLLER_DIR)/$(HPP_DIR)/LevelController.hpp
	$(CCO)

$(BUILD_DIR)/LevelManager.o : $(HOME_MODEL_DIR)/$(CPP_DIR)/LevelManager.cpp $(HOME_MODEL_DIR)/$(HPP_DIR)/LevelManager.hpp
	$(CCO)

$(BUILD_DIR)/MenuModel.o : $(HOME_MODEL_DIR)/$(CPP_DIR)/MenuModel.cpp $(HOME_MODEL_DIR)/$(HPP_DIR)/MenuModel.hpp
	$(CCO)

$(BUILD_DIR)/MenuView.o : $(HOME_VIEW_DIR)/$(CPP_DIR)/MenuView.cpp $(HOME_VIEW_DIR)/$(HPP_DIR)/MenuView.hpp
	$(CCO)

$(BUILD_DIR)/MenuController.o : $(HOME_CONTROLLER_DIR)/$(CPP_DIR)/MenuController.cpp $(HOME_CONTROLLER_DIR)/$(HPP_DIR)/MenuController.hpp
	$(CCO)

$(BUILD_DIR)/Main.o : $(SRC_DIR)/Main.cpp
	$(CCO)

clean :
	rm -rf *.o $(BUILD_DIR) $(EXEC)