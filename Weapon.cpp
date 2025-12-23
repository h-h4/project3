#include "Weapon.h"

Weapon::Weapon() : Item(), damage_(0) {}

Weapon::Weapon(std::string name, int price, int damage)
    : Item(name, price), damage_(damage) {
}

void Weapon::PrintInfo() const {
    std::cout << "[무기] 이름: " << name_ << " | 가격: " << price_
        << "G | 공격력: " << damage_ << " ATK" << std::endl;
}