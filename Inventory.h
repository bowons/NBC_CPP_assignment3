// Copyright bowons

#pragma once
#include <iostream>
#include <algorithm>
#include "Item.h"

// 연습 겸 요구사항 분석을 주석으로 적었는데 도전 기능부터는 안 적어야겠다.
// Item 뿐 아니라 Weapon, Potion 등 다양한 객체를 담을 수 있는 인벤토리를 템플릿 클래스로 작성
/*
    맴버 변수 private
    T* pItems_: 아이템 객체들을 저장할 동적 배열을 가리키는 포인터, new T[]를 통해 할당
    int capacity_ : 인벤토리가 최대로 저장 가능한 공간의 크기
    int size_ : 현재 인벤토리에 저장된 아이템의 실제 개수
*/

/*
    생성자 Inventory(int capacity = 10)
    매개변수로 인벤토리의 용량(capacity)을 받으며, 값을 전달하지 않으면 **기본값으로 10**이 설정됩니다.
    안정성을 위해, 만약 0 이하의 capacity 값이 들어오면 **최소 용량을 1로 보정**합니다.

    소멸자 ~Inventory()
    인벤토리 객체가 소멸될 때 delete[] pItems_를 호출하여 생성자에서 할당했던 메모리를 해제합니다.
    안전한 코드를 위해 메모리 해제 후 포인터를 nullptr로 설정합니다.
*/

/*
* void AddItem(const T& item)
* 새 아이템을 인벤토리에 추가
* size_가 capcity보다 작을 경우에만 추가하고 size를 1 증가시킴
* 인벤토리가 꽉 찼으면 "인벤토리가 꽉 찼습니다!" 메시지를 출력하고 아무 동작도 하지 않음
*/

/*
* void RemoveItem()
* 인벤토리의 가장 마지막에 추가된 아이템 제거
* 실제로 메모리를 지우는 게 아니라 아이템의 개수를 나타내는 size_를 1 감소시킴
* 인벤토리가 비어있다면 "인벤토리가 비어있습니다." 메시지 출력
*/

/*
* int GetSize() const
* 현재 인벤토리에 저장된 아이템의 개수를 반환
*/

/*
* int GetCapacity() const
* 인벤토리의 최대 용량 반환
*/

/*
* void PrintAllItems() const
* 인벤토리에 있는 모든 아이템 정보 화면에 출력
* for 반복문을 이용해 0번 인덱스부터 size_ - 1번 인덱스까지 순회하며, 각 아이템 객체의 PrintInfo() 멤버 함수를 호출
*/

template <typename T>
class Inventory {
private:
    T* pItems_;
    int capacity_;
    int size_;

public:

    Inventory(int capacity = 10) : capacity_(capacity > 0 ? capacity : 1), size_(0)
    {
        pItems_ = new T[capacity_];
    }

    ~Inventory()
    {
        delete[] pItems_;
        pItems_ = nullptr;
    }
    
    // 복사 생성자
    Inventory(const Inventory<T>& other) 
    {
        capacity_ = other.capacity_;
        size_ = other.size_;
        pItems_ = new T[capacity_];
        for (int i = 0; i < size_; ++i)
        {
            pItems_[i] = other.pItems_[i];
        }
        std::cout << "인벤토리 복사 완료" << std::endl;
    }

    void Assign(const Inventory<T>& other)
    {
        if (this == &other) return; // 자기 자신이면 아무 작업도 안함
        delete[] pItems_; // 대입 전 기존 메모리 삭제

        capacity_ = other.capacity_;
        size_ = other.size_;
        pItems_ = new T[capacity_];
        for (int i = 0; i < size_; ++i)
        {
            pItems_[i] = other.pItems_[i];
        }
        std::cout << "인벤토리 교체 완료" << std::endl;
    }
    
    void Resize(int newCapacity)
    {
        capacity_ = newCapacity;
        T* newItems = new T[capacity_];
        for (int i = 0; i < size_; ++i)
        {
            newItems[i] = pItems_[i];
        }

        delete[] pItems_;
        pItems_ = newItems;
    }

    void AddItem(const T& item)
    {
        if (size_ < capacity_)
        {
            pItems_[size_++] = item;
        }
        else
        {
             std::cout << "인벤토리가 꽉 찼습니다!" << std::endl;
             std::cout << "인벤토리 확장 중..." << std::endl;
             
             Resize(capacity_ * 2); // 용량 2배 확장
             pItems_[size_++] = item; // 확장 이후 아이템 추가
        }
    }

    void RemoveItem()
    {
        if (size_ > 0)
        {
            size_--;
        }
        else
        {
            std::cout << "인벤토리가 비어있습니다." << std::endl;
        }
    }
    
    int GetSize() const
    {
        return size_;
    }

    int GetCapacity() const
    {
        return capacity_;
    }

    void PrintAllItems() const
    {
        for (int i = 0; i < size_; ++i)
        {
            pItems_[i].PrintInfo();
        }
    }

    void SortItems()
    {
        std::sort(pItems_, pItems_ + size_, 
            // 두 Item 객체를 받아 가격을 기준으로 어떤 것이 먼저 와야 하는지 판단
            [](const T& a, const T& b) {
                return a.GetPrice() < b.GetPrice();
            }
        );
    }
};