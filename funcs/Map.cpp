#include "headers/Map.h"
#include <stdexcept>
#include <cstdlib>

int Map::validateSize(int size) {
    if (size < 5 || size > 50) {
        throw std::invalid_argument("Invalid map size");
    }

    return size;
}

Map::Map(int rows, int columns)
    :   rows(validateSize(rows)),
        columns(validateSize(columns)),
        cells(rows, std::vector<Cell>(columns, Cell(true)))  
{
}

int Map::getRows() const{
    return rows;
}

int Map::getColumns() const{
    return columns;
}

void Map::setUnwalkable(int row, int column){
    if (row < 0 || row >= rows || column < 0 || column >= columns){
        throw std::out_of_range("Invalid cell coordinates");
    }
    cells[row][column].setUnwalkable();
}

Cell& Map::getCell(int row, int column){
    if (row < 0 || row >= rows || column < 0 || column >= columns){
        throw std::out_of_range("Invalid cell coordinates");
    }
    return cells[row][column];
}

const Cell& Map::getCell(int row, int column) const{
    if (row < 0 || row >= rows || column < 0 || column >= columns){
        throw std::out_of_range("Invalid cell coordinates");
    }
    return cells[row][column];
}

void Map::placeRobot(Robot& robot, int row, int column){
    if (row < 0 || row >= rows || column < 0 || column >= columns){
        throw std::out_of_range("Invalid cell coordinates");
    }

    if (!getCell(row, column).isWalkable()){
        throw std::invalid_argument("Cell is not walkable");
    }

    if (getCell(row, column).isOccupied()){
        throw std::invalid_argument("Cell is occupied");
    }

    getCell(row, column).setRobot(&robot);
}

void Map::removeRobot(int row, int column) {
    if (row < 0 || row >= rows || column < 0 || column >= columns){
        throw std::out_of_range("Invalid cell coordinates");
    }
    if (!getCell(row, column).isOccupied()){
        throw std::invalid_argument("Cell is empty");
    }
    getCell(row, column).removeRobot();
}

void Map::moveRobot(int fromRow, int fromColumn, int toRow, int toColumn){
    //проверяем координаты
    if (fromRow < 0 || fromRow >= rows ||
        fromColumn < 0 || fromColumn >= columns ||
        toRow < 0 || toRow >= rows ||
        toColumn < 0 || toColumn >= columns){
        throw std::out_of_range("Invalid cell coordinates");
    }
    //проверяем расстояние перемещения
    if (std::abs(fromRow - toRow) + std::abs(fromColumn - toColumn) != 1){
        throw std::invalid_argument("Invalid movement distance");
    }
    //получаем робота из исходной клетки
    Cell& sourceCell = getCell(fromRow, fromColumn);
    Robot* robot = sourceCell.getRobot();
    if (robot == nullptr) {
        throw std::invalid_argument("Source cell is empty");
    }
    //проверяем целевую клетку
    Cell& targetCell = getCell(toRow, toColumn);
    if (!targetCell.isWalkable()){
        throw std::invalid_argument("Target cell is not walkable");
    }
    //если целевая клетка занята
    if (targetCell.isOccupied()){
        Robot* targetRobot = targetCell.getRobot();
        // Союзник
        if (robot->getTeam() == targetRobot->getTeam()){
            robot->interact(*targetRobot);
            return;
        }
        // Противник
        if (!robot->spendEnergy(2)){
            throw std::invalid_argument("Not enough energy");
        }
        robot->interact(*targetRobot);
        //если противник уничтожен, занимаем его клетку
        if (!targetRobot->isAlive()){
            targetCell.removeRobot();
            sourceCell.removeRobot();
            targetCell.setRobot(robot);
        }
        return;
    }
    //если целевая клетка свободна
    if (!robot->spendEnergy(1)){
        throw std::invalid_argument("Not enough energy");
    }
    targetCell.setRobot(robot);
    sourceCell.removeRobot();
}