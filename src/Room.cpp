#include "Room.h"
#include <iostream>
#include <algorithm>

// TODO: Implement Room constructor
Room::Room(const std::string &name, const std::string &description)
    : name(name), description(description), visited(false), monster(NULL)
{
}

// TODO: Implement Room destructor
Room::~Room()
{
    // TODO: Clean up monster and items
    if (monster != NULL)
    {
        delete monster;
        monster = NULL;
    }
    for (int i = 0; i < (int)items.size(); i++)
    {
        delete items[i];
    }
    items.clear();
}

// TODO: Implement display
// HINTS:
// - Print formatted room information with decorative borders
// - Format:
//   ========================================
//   Room Name
//   ========================================
//   Description text
//
//   [If monster] A MonsterName blocks your path!
//
//   [If items] Items here:
//     - item1
//     - item2
//
//   Exits: north, south, east
//   ========================================
//
void Room::display() const
{
    // TODO: Display Room Informatiom
    std::cout << "========================================" << std::endl;
    std::cout << getName() << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << getDescription() << std::endl;
    std::cout << std::endl;

    if (monster && monster->isAlive())
    {
        std::cout << "A " << monster->getName() << " blocks your path!" << std::endl;
        std::cout << std::endl;
    }

    if (!items.empty())
    {
        std::cout << "Items here:" << std::endl;
        for (int i = 0; i < (int)items.size(); i++)
        {
            std::cout << "  - " << items[i]->getName() << std::endl;
        }
        std::cout << std::endl;
    }
    displayExits();
    std::cout << "========================================" << std::endl;
}

// TODO: Implement displayExits
// HINTS:
// - Print "Exits: "
// - Iterate through exits map using iterator
// - Print each direction (the key) separated by commas
// - Example output: "Exits: north, south, east"
//
void Room::displayExits() const
{
    // TODO: Display available exits
    std::cout << "Exits: ";
    if (exits.empty())
    {
        std::cout << "No Exit" << std::endl;
    }
    else
    {
        std::map<std::string, Room *>::const_iterator it = exits.begin();
        while (it != exits.end())
        {
            std::cout << it->first;
            ++it;
            if (it != exits.end())
            {
                std::cout << ", ";
            }
        }
        std::cout << std::endl;
    }
}

// TODO: Implement addExit
// HINTS:
// - Check if room pointer is not NULL
// - Add to exits map: exits[direction] = room
//
void Room::addExit(const std::string &direction, Room *room)
{
    // TODO: Add exit to map
    if (room != NULL)
    {
        exits[direction] = room;
    }
}

// TODO: Implement getExit
// HINTS:
// - Look up direction in exits map
// - Use exits.find(direction)
// - If not found, return NULL
//
Room *Room::getExit(const std::string &direction) const
{
    // TODO: Look up and return exit
    std::map<std::string, Room *>::const_iterator it = exits.find(direction);
    if (it == exits.end())
    {
        return NULL;
    }
    return it->second;
}

// TODO: Implement hasExit
// HINTS:
// - Check if direction exists in exits map
bool Room::hasExit(const std::string &direction) const
{
    // TODO: Check if exit exists
    return exits.find(direction) != exits.end();
}

// TODO: Implement clearMonster
// HINTS:
// - If monster exists, delete it
// - Set monster pointer to NULL
//
void Room::clearMonster()
{
    // TODO: Delete and clear monster
    if (monster)
    {
        delete monster;
        monster = NULL;
    }
}

// TODO: Implement addItem
// HINTS:
// - Check if item pointer is not NULL
// - Add to items vector using push_back()
//
void Room::addItem(Item *item)
{
    // TODO: Add item to room
    if (item)
    {
        items.push_back(item);
    }
}

// TODO: Implement removeItem
// HINTS:
// - Search items vector for item by name (case-insensitive)
// - If found: erase from vector (DON'T delete - ownership transferred)
//
void Room::removeItem(const std::string &item_name)
{
    // TODO: Find and remove item from room
    for (int i = 0; i < (int)items.size(); i++)
    {
        std::string current_name = items[i]->getName();
        std::transform(current_name.begin(), current_name.end(), current_name.begin(), ::tolower);
        std::string search_name = item_name;
        std::transform(search_name.begin(), search_name.end(), search_name.begin(), ::tolower);
        if (current_name == search_name)
        {
            items.erase(items.begin() + i);
            return;
        }
    }
}

// TODO: Implement displayItems
// HINTS:
// - Print each item's name in a list
// - Format: "  - ItemName"
//
void Room::displayItems() const
{
    // TODO: Display all items in room
    for (int i = 0; i < (int)items.size(); i++)
    {
        std::cout << "  - " << items[i]->getName() << std::endl;
    }
}

// TODO: Implement getItem
// HINTS:
// - Search items vector for item by name (case-insensitive)
// - If found, return pointer to item
// - If not found, return NULL
//
Item *Room::getItem(const std::string &item_name)
{
    // TODO: Find and return item pointer
    for (int i = 0; i < (int)items.size(); i++)
    {
        std::string current_name = items[i]->getName();
        std::transform(current_name.begin(), current_name.end(), current_name.begin(), ::tolower);
        std::string search_name = item_name;
        std::transform(search_name.begin(), search_name.end(), search_name.begin(), ::tolower);
        if (current_name == search_name)
        {
            return items[i];
        }
    }
    return NULL;
}
