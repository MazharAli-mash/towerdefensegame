#include "Enemy.h"

Enemy::Enemy(std::string enemyName, int enemyHp, int enemyDamage, int goldReward, int xpGiven) {
    name       = enemyName;
    hp         = enemyHp;
    maxHp      = enemyHp;
    damage     = enemyDamage;
    reward     = goldReward;
    xpReward   = xpGiven;
    pathIndex  = 0;    // starts at the beginning of the path (at S)
    alive      = true;
}

// Move one step forward along the path
// Returns true if the enemy has reached the last step (the exit)
bool Enemy::move(const std::vector<Position>& path) {
    if (!alive) return false;

    pathIndex++;  // take one step forward

    // Check if we walked off the end of the path
    if (pathIndex >= (int)path.size()) {
        std::cout << name << " reached the exit!\n";
        alive = false;
        return true;  // signal that the player should take damage
    }

    return false;  // not at the exit yet
}

void Enemy::takeDamage(int amount) {
    hp -= amount;
    if (hp <= 0) {
        hp    = 0;
        alive = false;
        std::cout << name << " was defeated!\n";
    }
}

void Enemy::showInfo() {
    std::cout << "[Enemy] " << name
              << "  HP: " << hp << "/" << maxHp
              << "  Step: " << pathIndex << "\n";
}
