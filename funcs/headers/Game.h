#pragma once
#include "Map.h"
#include "Robot.h"
#include <vector>
#include <memory>

class Game{
private:
    Map map;
    std::unique_ptr<Robot> player;
    std::vector<std::unique_ptr<Robot>> enemies;
    bool gameOver;
    int turn;

public:
    Game(int rows, int columns);
    void setPlayer(std::unique_ptr<Robot> robot, int row, int column);
    void addEnemy(std::unique_ptr<Robot> robot, int row, int column);
    void playerTurn(int toRow, int toColumn);
    void enemyTurn();
    void endTurn();
    bool isVictory() const;
    bool isDefeat() const;
    bool isGameOver() const;
    void playTurn(int toRow, int toColumn);
    int getTurn() const;
    const Map& getMap() const;
    void addObstacle(int row, int column);
};