#pragma once
// Copyright bowons

#include <iostream>
#include <string>

/*
* 인벤토리에 저장될 아이템 클래스 이름과 가격 등의 정보 포함
*/

class Item {
private:
    std::string name_;
    int price_;

public:
    Item(const std::string& name = "", int price = 0)
        : name_(name), price_(price) {}

    // 정보를 출력하는 멤버 함수
    void PrintInfo() const {
        std::cout << "[이름: " << name_ << ", 가격: " << price_ << "G]" << std::endl;
    }

    int GetPrice() const {
        return price_;
    }

    const std::string& GetName() {
        return name_;
    }
};

