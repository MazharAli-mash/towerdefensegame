#include "Player.h"

// Constructor - runs when we write: Player p("Mazhar");
Player::Player(std::string playerName) {
    name   = playerName;
    hp     = 100;
    maxHp  = 100;
    gold   = 150;   // starting gold to buy first towers
    xp     = 0;
    level  = 1;
}

void Player::showHUD() {
    std::cout << "-------------------------------------\n";
    std::cout << "Player : " << name << "  |  Level " << level << "\n";
    std::cout << "HP     : " << hp << " / " << maxHp << "\n";
    std::cout << "Gold   : " << gold << "\n";
    std::cout << "XP     : " << xp << "\n";
    std::cout << "-------------------------------------\n";
}

void Player::takeDamage(int amount) {
    hp -= amount;
    // Don't let HP go below 0
    if (hp < 0) hp = 0;
    std::cout << name << " took " << amount << " damage! HP: " << hp << "\n";
}

void Player::gainXP(int amount) {
    xp += amount;
    std::cout << name << " gained " << amount << " XP!\n";
    checkLevelUp();
}

void Player::checkLevelUp() {
    // Simple rule: need level * 100 XP to level up
    int needed = level * 100;
    if (xp >= needed) {
        xp -= needed;   // spend the XP
        level++;
        std::cout << "*** LEVEL UP! You are now level " << level << " ***\n";
    }
}

bool Player::isAlive() {
    return hp > 0;
}
