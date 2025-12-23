#include "Inventory.h"
#include "Item.h"
#include "Potion.h"
#include "Weapon.h"
#include <iostream>
#include <string>
#include <limits> 
#include <cstdlib> 

using namespace std;

void WaitForKey() {
    cout << "\n(엔터를 누르면 메뉴로 돌아갑니다...)";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void DisplayMenu() {
    cout << "\n===============================" << endl;
    cout << "   [ 인벤토리 관리 시스템 ]" << endl;
    cout << "===============================" << endl;
    cout << "1. 아이템 추가" << endl;
    cout << "2. 마지막 아이템 삭제" << endl;
    cout << "3. 전체 아이템 출력" << endl;
    cout << "4. 아이템 정렬" << endl;
    cout << "0. 프로그램 종료" << endl;
    cout << "===============================" << endl;
    cout << "선택 >> ";
}

bool CompareByName(const Item& a, const Item& b) { return a.getName() < b.getName(); }
bool CompareByPrice(const Item& a, const Item& b) { return a.getPrice() < b.getPrice(); }


int main() {
    Inventory<Item> myInventory(3);
    int choice = -1;

    while (true) {
        system("cls");

        DisplayMenu();

        if (!(cin >> choice)) {
            cout << "※ 숫자를 입력해주세요." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "(엔터를 누르면 다시 시도합니다)";
            cin.get();
            continue;
        }

        if (choice == 0) {
            cout << "프로그램을 종료합니다." << endl;
            break;
        }

        cout << "\n-------------------------------" << endl;

        switch (choice) {
        case 1: {
            int typeChoice;
            cout << "[추가] 1.일반  2.포션  3.무기 >> ";
            cin >> typeChoice;

            string name;
            int price;
            cout << "이름: "; cin >> name;
            cout << "가격: "; cin >> price;

            if (typeChoice == 1) myInventory.AddItem(Item(name, price));
            else if (typeChoice == 2) {
                int heal; cout << "회복량: "; cin >> heal;
                myInventory.AddItem(Potion(name, price, heal));
            }
            else if (typeChoice == 3) {
                int dmg; cout << "공격력: "; cin >> dmg;
                myInventory.AddItem(Weapon(name, price, dmg));
            }
            else cout << "잘못된 선택입니다." << endl;

            break;
        }
        case 2:
            myInventory.RemoveLastItem();
            break;
        case 3:
            myInventory.PrintAllItems();
            break;
        case 4: {
            int sortType;
            cout << "[정렬] 1.이름순  2.가격순 >> ";
            cin >> sortType;
            if (sortType == 1) myInventory.SortItems(CompareByName);
            else if (sortType == 2) myInventory.SortItems(CompareByPrice);
            break;
        }
        default:
            cout << "없는 메뉴입니다." << endl;
            break;
        }
        WaitForKey();
    }

    return 0;
}