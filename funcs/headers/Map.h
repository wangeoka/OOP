#pragma once
#include <vector>
#include "Cell.h"

class Map{
private:
    int rows;
    int columns;
    std::vector<std::vector<Cell>> cells;
    static constexpr int MIN_SIZE = 5;
    static constexpr int MAX_SIZE = 50;
    static int validateSize(int size);
public:
    Map(int rows, int columns);
    int getRows() const;
    int getColumns() const;
    void setUnwalkable(int row, int column);
    Cell& getCell(int row, int column);
    const Cell& getCell(int row, int column) const;
    void placeRobot(Robot& robot, int row, int column);
    void removeRobot(int row, int column);
    void moveRobot(int fromRow, int fromColumn, int toRow, int toColumn);
};