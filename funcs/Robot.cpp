#include "headers/Robot.h"
#include <stdexcept>

Robot::Robot(int maxHealth, int attack, int maxEnergy, int experienceThreshold, Team team)
    :   health(maxHealth),
        maxHealth(maxHealth),
        attack(attack),
        energy(maxEnergy),
        maxEnergy(maxEnergy),
        experience(0),
        experienceThreshold(experienceThreshold),
        rank(1),
        team(team)
{
    if (maxHealth <= 0) {
        throw std::invalid_argument("Invalid Health. Value must be greater than 0.");
    }
    if (attack <= 0) {
        throw std::invalid_argument("Invalid Attack. Value must be greater than 0.");
    }
    if (maxEnergy <= 0) {
        throw std::invalid_argument("Invalid Energy. Value must be greater than 0.");
    }
    if (experienceThreshold <= 0) {
        throw std::invalid_argument("Invalid Experience Threshold. Value must be greater than 0.");
    }
}

int Robot::getHealth() const {
    return health;
}

int Robot::getMaxHealth() const {
    return maxHealth;
}

int Robot::getAttack() const {
    return attack;
}

int Robot::getEnergy() const {
    return energy;
}

int Robot::getMaxEnergy() const {
    return maxEnergy;
}

int Robot::getExperience() const {
    return experience;
}

int Robot::getExperienceThreshold() const {
    return experienceThreshold;
}

int Robot::getRank() const {
    return rank;
}

Team Robot::getTeam() const {
    return team;
}

void Robot::takeDamage(int amount){
    if (amount < 0) {
        throw std::invalid_argument("Invalid damage amount. Value must be non-negative.");
    }
    health -= amount;
    if (health < 0){
        health = 0;
    }
}

//Вспомогательный метод класса для heal и restoreEnergy.
void Robot::increaseValue(int& value, int maxValue, int amount){
    if (amount < 0){
        throw std::invalid_argument("Invalid increase amount. Value must be non-negative.");
    }
    if (amount >= maxValue - value){
        value = maxValue;
    }
    else {
        value += amount;
    }
}

void Robot::heal(int amount){
    increaseValue(health, maxHealth, amount);
}

void Robot::restoreEnergy(int amount){
    increaseValue(energy, maxEnergy, amount);
}

bool Robot::spendEnergy(int amount){
    if (amount < 0){
        throw std::invalid_argument("Invalid energy spend amount. Value must be non-negative.");
    }
    if (amount > energy){
        return false;
    }
    energy -= amount;
    return true;
}

bool Robot::isAlive() const{
    return health > 0;
}

void Robot::levelUp(){
    constexpr int healthIncrease = 20;
    constexpr int energyIncrease = 10;
    constexpr int attackIncrease = 5;
    rank++;
    maxHealth += healthIncrease;
    maxEnergy += energyIncrease;
    attack += attackIncrease;
    heal(healthIncrease);
    restoreEnergy(energyIncrease);
}

void Robot::gainExperience(int amount){
    if (amount < 0){
        throw std::invalid_argument("Invalid experience gain amount. Value must be non-negative.");
    }
    experience += amount;
    while (experience >= experienceThreshold){
        experience -= experienceThreshold;
        levelUp();
    }
}

void Robot::interact(Robot& target){
    if (this == &target){
        throw std::invalid_argument("Robot cannot interact with itself.");
    }
    if (!target.isAlive() || !isAlive()){
        throw std::invalid_argument("Robot must be alive");
    }
    if (team == target.getTeam()){
        target.heal(10);
    }
    else{
        target.takeDamage(attack);
    }
}