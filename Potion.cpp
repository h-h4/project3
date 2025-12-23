#include "Potion.h"

Potion::Potion() : Item(), healAmount_(0) {}

Potion::Potion(std::string name, int price, int heal)
    : Item(name, price), healAmount_(heal) {
}

void Potion::PrintInfo() const {
    std::cout << "[포션] 이름: " << name_ << " | 가격: " << price_
        << "G | 회복량: " << healAmount_ << "HP" << std::endl;
}