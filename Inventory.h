#pragma once
#include "Item.h"

#include <vector>
#include <memory>
#include <iostream>
#include <algorithm>
using namespace std;

template <typename T>
class Inventory
{
private:
    T* pItems_;    
    int capacity_; 
    int size_;     

public:
    Inventory(int capacity = 10) {
        if (capacity <= 0) {
            capacity = 1; }
        capacity_ = capacity;
        size_ = 0;
        pItems_ = new T[capacity_];
    }

    ~Inventory() {
        if (pItems_ != nullptr) {
            delete[] pItems_;
            pItems_ = nullptr; 
        }
    }

    void AddItem(const T& item) {
        if (size_ >= capacity_) {
            cout << "인벤토리가 꽉 찼습니다. 용량을 2배로 늘립니다." << endl;
            Resize(capacity_ * 2);
        }
        pItems_[size_++] = item;
    }

    void RemoveLastItem() {
        if (size_ <= 0) {
            cout << "인벤토리가 비어있습니다." << endl;
            return;
        }
        size_--;
    }

    Inventory(const Inventory<T>& other) {
        capacity_ = other.capacity_;
        size_ = other.size_;
        pItems_ = new T[capacity_];
        for (int i = 0; i < size_; ++i) {
            pItems_[i] = other.pItems_[i];
        }
        cout << "인벤토리 복사" << endl;
    }

    void Assign(const Inventory<T>& other) {
        if (this == &other) return;

        delete[] pItems_;

        capacity_ = other.capacity_;
        size_ = other.size_;
        pItems_ = new T[capacity_];
        for (int i = 0; i < size_; ++i) {
            pItems_[i] = other.pItems_[i];
        }
        cout << "인벤토리 대입" << endl;
    }
    void Resize(int newCapacity) {
        if (newCapacity <= capacity_) return;

        T* pNewItems = new T[newCapacity];

        for (int i = 0; i < size_; ++i) {
            pNewItems[i] = pItems_[i];
        }

        delete[] pItems_;
        pItems_ = pNewItems;
        capacity_ = newCapacity;

        cout << "인벤토리 확장 완료! (현재 용량: " << capacity_ << ")" << endl;
    }

    void SortItems(bool (*compare)(const T&, const T&)) {
        if (size_ <= 1) return;

        std::sort(pItems_, pItems_ + size_, compare);
        cout << "아이템 정렬 완료" << endl;
    }

    int GetSize() const { return size_; }
    int GetCapacity() const { return capacity_; }


    void PrintAllItems() const {
        cout << "\n--- 인벤토리 목록 (" << size_ << "/" << capacity_ << ") ---" << endl;

        if (size_ == 0) {
            cout << "(비어있음)" << endl;
        }
        else {
            for (int i = 0; i < size_; ++i) {
                pItems_[i].PrintInfo();
            }
        }
        cout << "------------------------------------------" << endl;
    }
};

