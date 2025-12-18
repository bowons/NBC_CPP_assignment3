// Copyright bowons

#include <iostream>
#include "Item.h"
#include "Inventory.h"

int main()
{
    Inventory<Item>* itemInventory = new Inventory<Item>();
    for (int i = 0; i < 11; ++i)
    {
        itemInventory->AddItem(Item("Item" + std::to_string(i), i * 100));
    }

    itemInventory->PrintAllItems();
    std::cout << "ItemCapacity : " << itemInventory->GetCapacity() << std::endl;

    itemInventory->Resize(25);
    for (int i = 0; i < 14; ++i)
    {
        itemInventory->AddItem(Item("Item" + std::to_string(i), i * 100));
    }

    itemInventory->PrintAllItems();
    std::cout << "ItemCapacity : " << itemInventory->GetCapacity() << std::endl;

    itemInventory->SortItems();
    itemInventory->PrintAllItems();

    Inventory<Item>* itemInventory2 = new Inventory<Item>(*itemInventory);
    itemInventory2->PrintAllItems();

    itemInventory->Assign(*itemInventory2);

    delete itemInventory;
    delete itemInventory2;
}
