#pragma once
#include "Team.h"

class Robot {
    private:
        int health;
        int maxHealth;
        int attack;
        int energy;
        int maxEnergy;
        int experience;
        int experienceThreshold;
        int rank;
        Team team;

        void increaseValue(int& value, int maxValue, int amount);
        void levelUp();

    public:
        Robot(int maxHealth, int attack, int maxEnergy, int experienceThreshold, Team team);
        int getHealth() const;
        int getMaxHealth() const;
        int getAttack() const;
        int getEnergy() const;
        int getMaxEnergy() const;
        int getExperience() const;
        int getExperienceThreshold() const;
        int getRank() const;
        Team getTeam() const;

        void takeDamage(int amount);
        void heal(int amount);
        void restoreEnergy(int amount);
        void gainExperience(int amount);
        void interact(Robot& target);

        bool spendEnergy(int amount);
        bool isAlive() const;
};
