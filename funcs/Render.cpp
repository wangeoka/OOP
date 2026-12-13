#include "headers/Render.h"
#include <iostream>

void Render::render(const Game& game) const{
    const Map& map = game.getMap();
    for (int row = 0; row < map.getRows(); row++){
        for (int column = 0; column < map.getColumns(); column++) {
            const Cell& cell = map.getCell(row, column);
            if (!cell.isWalkable()) {
                std::cout << "# ";
            }
            else if (cell.isOccupied()) {
                const Robot* robot = cell.getRobot();

                if (robot->getTeam() == Team::player){
                    std::cout << "P ";
                }
                else {
                    std::cout << "E ";
                }
            }
            else {
                std::cout << ". ";
            }
        }
        std::cout << '\n';
    }
}