#pragma once
#include <iostream>
#include <string>

class Item {
protected:
    std::string name_;
    int price_;

public:
    Item();
    Item(std::string name, int price);
    virtual ~Item();

    virtual void PrintInfo() const;

    std::string getName() const { return name_; }
    int getPrice() const { return price_; }
};