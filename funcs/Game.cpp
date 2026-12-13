#include "headers/Game.h"
#include <stdexcept>
#include <utility>

Game::Game(int rows, int columns)
    : map(rows, columns),
      player(nullptr),
      enemies(),
      gameOver(false),
      turn(1)
{
}

void Game::setPlayer(std::unique_ptr<Robot> robot, int row, int column){
    if (robot == nullptr){
        throw std::invalid_argument("Player cannot be null");
    }
    if (robot->getTeam() != Team::player){
        throw std::invalid_argument("Robot must belong to player team");
    }
    if (player != nullptr){
        throw std::invalid_argument("Player already exists");
    }
    map.placeRobot(*robot, row, column);
    player = std::move(robot);
}

void Game::addEnemy(std::unique_ptr<Robot> robot, int row, int column){
    if (robot == nullptr){
        throw std::invalid_argument("Enemy cannot be null");
    }
    if (robot->getTeam() != Team::enemy){
        throw std::invalid_argument("Robot must belong to enemy team");
    }
    map.placeRobot(*robot, row, column);
    enemies.push_back(std::move(robot));
}

void Game::playerTurn(int toRow, int toColumn){
    if (player == nullptr || !player->isAlive()){
        throw std::invalid_argument("Player is not alive");
    }
    for (int row = 0; row < map.getRows(); row++){
        for (int column = 0; column < map.getColumns(); column++){
            if (map.getCell(row, column).getRobot() == player.get()){
                map.moveRobot(row, column, toRow, toColumn);
                return;
            }
        }
    }
    throw std::runtime_error("Player was not found on the map");
}

void Game::enemyTurn() {
    if (player == nullptr || !player->isAlive()){
        return;
    }
    //находим координаты игрока
    int playerRow = -1;
    int playerColumn = -1;
    for (int row = 0; row < map.getRows(); row++){
        for (int column = 0; column < map.getColumns(); column++) {
            if (map.getCell(row, column).getRobot() == player.get()){
                playerRow = row;
                playerColumn = column;
            }
        }
    }
    if (playerRow == -1){
        return;
    }
    //перебираем всех врагов
    for (auto& enemy : enemies){
        if (!enemy->isAlive() || !player->isAlive()){
            continue;
        }
        int enemyRow = -1;
        int enemyColumn = -1;
        //находим координаты врага
        for (int row = 0; row < map.getRows(); row++){
            for (int column = 0; column < map.getColumns(); column++){
                if (map.getCell(row, column).getRobot() == enemy.get()) {
                    enemyRow = row;
                    enemyColumn = column;
                }
            }
        }
        if (enemyRow == -1){
            continue;
        }
        //определяем возможные направления движения к игроку
        std::vector<std::pair<int, int>> candidates;
        if (playerRow != enemyRow){
            candidates.push_back({
                enemyRow + (playerRow > enemyRow ? 1 : -1),
                enemyColumn
            });
        }
        if (playerColumn != enemyColumn){
            candidates.push_back({
                enemyRow,
                enemyColumn + (playerColumn > enemyColumn ? 1 : -1)
            });
        }
        //пытаемся сделать один шаг
        for (const auto& position : candidates){
            int targetRow = position.first;
            int targetColumn = position.second;
            Cell& targetCell = map.getCell(targetRow, targetColumn);
            if (!targetCell.isWalkable()){
                continue;
            }
            if (targetCell.isOccupied() && targetCell.getRobot()->getTeam() == Team::enemy) {
                continue;
            }
            int energyCost = targetCell.isOccupied() ? 2 : 1;
            if (enemy->getEnergy() < energyCost){
                continue;
            }
            map.moveRobot(
                enemyRow,
                enemyColumn,
                targetRow,
                targetColumn
            );
            break;
        }
    }
}

void Game::endTurn() {
    constexpr int energyRestore = 5;
    //восстанавливаем энергию игрока
    if (player != nullptr && player->isAlive()){
        player->restoreEnergy(energyRestore);
    }
    //восстанавливаем энергию врагов
    for (auto& enemy : enemies) {
        if (enemy != nullptr && enemy->isAlive()){
            enemy->restoreEnergy(energyRestore);
        }
    }
    //переходим к следующему ходу
    turn++;
}

bool Game::isVictory() const{
    if (player == nullptr || !player->isAlive()){
        return false;
    }
    for (const auto& enemy : enemies){
        if (enemy->isAlive()) {
            return false;
        }
    }
    return true;
}

bool Game::isDefeat() const{
    return player == nullptr || !player->isAlive();
}

bool Game::isGameOver() const{
    return isVictory() || isDefeat();
}

void Game::playTurn(int toRow, int toColumn){
    if (gameOver || isGameOver()){
        gameOver = true;
        return;
    }
    //ход игрока
    playerTurn(toRow, toColumn);
    //проверяем окончание игры
    if (isGameOver()){
        gameOver = true;
        endTurn();
        return;
    }
    //ходы врагов
    enemyTurn();
    //завершаем ход и восстанавливаем энергию
    endTurn();
    //проверяем состояние игры
    gameOver = isGameOver();
}

void Game::addObstacle(int row, int column) {
	map.setUnwalkable(row, column);
}

int Game::getTurn() const{
    return turn;
}

const Map& Game::getMap() const {
    return map;
}