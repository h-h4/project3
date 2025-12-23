#include "Item.h"

Item::Item() : name_("Unknown"), price_(0) {}

Item::Item(std::string name, int price) : name_(name), price_(price) {}

Item::~Item() {}

void Item::PrintInfo() const {
    std::cout << "[아이템] 이름: " << name_ << " | 가격: " << price_ << "G" << std::endl;
}