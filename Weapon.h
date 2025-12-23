#pragma once
#include "Item.h"

class Weapon : public Item {
private:
    int damage_;

public:
    Weapon();
    Weapon(std::string name, int price, int damage);

    void PrintInfo() const override;
};