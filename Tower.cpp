#include "Tower.h"

Tower::Tower(std::string towerName, int gridRow, int gridCol, int towerDamage, int towerCost) {
    name   = towerName;
    row    = gridRow;
    col    = gridCol;
    damage = towerDamage;
    cost   = towerCost;
}

// Attack one enemy - deal this tower's damage to it
void Tower::attack(Enemy& target, int bonusDmg) {
    if (!target.alive) return;

    int totalDmg = damage + bonusDmg;
    std::cout << name << " attacks " << target.name
              << " for " << totalDmg << " damage!\n";
    target.takeDamage(totalDmg);
}

void Tower::showInfo() {
    std::cout << "[Tower] " << name
              << "  DMG: " << damage
              << "  Cost: " << cost << " gold"
              << "  Position: (" << row << ", " << col << ")\n";
}
