#pragma once
#include "Item.h"

class Potion : public Item {
private:
    int healAmount_;

public:
    Potion();
    Potion(std::string name, int price, int heal);

    void PrintInfo() const override;
};