#pragma once
#include "Robot.h"

class Cell{
private:
    bool walkable;
    Robot* robot; 
public:
    Cell(bool walkable);
    bool isWalkable() const;
    bool isOccupied() const;
    Robot* getRobot() const;
    
    void setRobot(Robot* robot); 
    void removeRobot();
    void setUnwalkable();
    void setWalkable();
};