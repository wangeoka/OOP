#include "headers/Cell.h"
#include <stdexcept>

bool Cell::isWalkable() const{
    return walkable;
}

bool Cell::isOccupied() const{
    return robot != nullptr;
}

Robot* Cell::getRobot() const{
    return robot;
}

void Cell::setRobot(Robot* robot) {
    if (!isWalkable()) {
        throw std::invalid_argument("Cell is not walkable");
    }

    if (isOccupied()) {
        throw std::invalid_argument("Cell is occupied");
    }
    this->robot = robot;
}

void Cell::removeRobot(){
    this->robot = nullptr;
}

void Cell::setUnwalkable(){
    walkable = false;
}

void Cell::setWalkable(){
    walkable = true;
}

Cell::Cell(bool walkable)
    :   walkable(walkable),
        robot(nullptr)
{

}