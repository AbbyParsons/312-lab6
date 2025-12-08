#include "Game.h"
#include <iostream>
#include <sstream>
#include <algorithm>

// TODO: Implement Game constructor
Game::Game() : player(NULL), current_room(NULL),
               game_over(false), victory(false)
{
}

// TODO: Implement Game destructor
Game::~Game()
{
    // TODO: Clean up player and all rooms
    if (player != NULL)
    {
        delete player;
        player = NULL;
    }
    for (std::map<std::string, Room *>::iterator it = world.begin(); it != world.end(); ++it)
    {
        delete it->second;
    }
    world.clear();
}

// TODO: Implement initializeWorld
// HINTS:
// - Create all rooms with new
// - Add each room to world using addRoom()
// - Connect rooms using connectRooms()
// - Add monsters to appropriate rooms using room->setMonster()
// - Add items to rooms using room->addItem()
// - Set current_room to starting room (entrance)
//
// SUGGESTED WORLD LAYOUT:
//                [Throne Room]
//                     |
//     [Armory] - [Hallway] - [Treasury]
//                     |
//                 [Entrance]
//
// MONSTERS:
// - Hallway: Goblin
// - Armory: Skeleton
// - Treasury: Skeleton
// - Throne Room: Dragon (boss!)
//
// ITEMS:
// - Entrance: Small Potion
// - Armory: Iron Sword, Chain Mail
// - Treasury: Health Potion
//
void Game::initializeWorld()
{
    // TODO: Create rooms
    // Room* entrance = new Room("Dungeon Entrance", "A dark stone corridor...");
    Room *entrance = new Room("Dungeon Entrance", "A dark stone corridor...");
    Room *hallway = new Room("Hallway", "A creepy hallway with several doors.");
    Room *armory = new Room("Armory", "Weapons and armour everywhere! However, they seem decorative.");
    Room *treasury = new Room("Treasury", "Valubles! We should steal these...");
    Room *throne_room = new Room("Throne Room", "An intense glare pierces through the room... \nWho must be soverign over this dungeon?");

    // TODO: Add rooms to world
    addRoom(entrance);
    addRoom(hallway);
    addRoom(armory);
    addRoom(treasury);
    addRoom(throne_room);

    // TODO: Connect rooms bidirectionally
    connectRooms("Dungeon Entrance", "north", "Hallway");
    connectRooms("Hallway", "west", "Armory");
    connectRooms("Hallway", "east", "Treasury");
    connectRooms("Hallway", "north", "Throne Room");

    // TODO: Add monsters
    hallway->setMonster(new Goblin());
    armory->setMonster(new Skeleton());
    treasury->setMonster(new Skeleton());
    throne_room->setMonster(new Dragon());

    // TODO: Add items
    entrance->addItem(new Consumable("Small Potion", "Restores 10 HP", 10));
    armory->addItem(new Weapon("Iron Sword", "A shiny iron blade", 5));
    armory->addItem(new Armor("Chain Mail", "Protective against slashes", 3));
    treasury->addItem(new Consumable("Health Potion", "Restores 50 HP", 50));

    // TODO: Set starting room
    current_room = entrance;
}

// TODO: Implement createStartingInventory
// HINTS:
// - Give player starting weapon: Rusty Dagger (damage +2)
// - Give player starting food: Bread (heals 5 HP)
// - Use: player->addItem(new Weapon(...))
//
void Game::createStartingInventory()
{
    // TODO: Give player starting items
    if (!player)
    {
        return;
    }
    player->addItem(new Weapon("Rusty Dagger", "This is better than nothing", 2));
    player->addItem(new Consumable("Bread", "Rather stale, but heals 5 HP", 5));
}

// TODO: Implement addRoom
// HINTS:
// - Check if room pointer is not NULL
// - Add to world map using room's name as key
// - Use: world[room->getName()] = room
//
void Game::addRoom(Room *room)
{
    // TODO: Add room to world map
    if (room != NULL)
    {
        world[room->getName()] = room;
    }
}

// TODO: Implement connectRooms
// HINTS:
// - Look up both rooms in world map
// - If both exist:
//   - Add forward direction: room1->addExit(direction, room2)
//   - Determine reverse direction:
//     * north ↔ south
//     * east ↔ west
//   - Add reverse direction: room2->addExit(reverse, room1)
//
void Game::connectRooms(const std::string &room1_name, const std::string &direction,
                        const std::string &room2_name)
{
    // TODO: Connect rooms bidirectionally
    std::map<std::string, Room *>::iterator it1 = world.find(room1_name);
    std::map<std::string, Room *>::iterator it2 = world.find(room2_name);

    if (it1 != world.end() && it2 != world.end())
    {
        Room *room1 = it1->second;
        Room *room2 = it2->second;

        room1->addExit(direction, room2);
        // bidirectionality
        std::string reverse_direction;
        if (direction == "north")
        {
            reverse_direction = "south";
        }
        else if (direction == "south")
        {
            reverse_direction = "north";
        }
        else if (direction == "east")
        {
            reverse_direction = "west";
        }
        else if (direction == "west")
        {
            reverse_direction = "east";
        }
        room2->addExit(reverse_direction, room1);
    }
}

// TODO: Implement run - main game loop
// HINTS:
// - Print welcome message and game title
// - Get player name from input
// - Create player: player
// - Call initializeWorld()
// - Call createStartingInventory()
// - Display starting room
// - Mark starting room as visited
// - Main loop:
//   - Print prompt: "> "
//   - Get command (use std::getline)
//   - Convert to lowercase (use std::transform)
//   - Call processCommand()
//   - Check victory condition
//   - Check defeat condition (player dead)
//
void Game::run()
{
    // TODO: Implement Game Loop
    std::cout << "===== WELCOME TO DUNGEON CRAWLER! ======" << std::endl;
    std::cout << std::endl;

    std::string player_name;
    std::cout << "Enter your name: ";
    std::getline(std::cin, player_name);
    std::cout << std::endl;
    player = new Player(player_name);
    initializeWorld();
    createStartingInventory();
    current_room->display();
    current_room->markVisited();
    while (!game_over && player->isAlive())
    {
        std::cout << "> ";
        std::string command;
        std::getline(std::cin, command);
        std::transform(command.begin(), command.end(), command.begin(), ::tolower);
        processCommand(command);

        if (victory)
        {
            std::cout << std::endl;
            std::cout << "===== You Win! =====" << std::endl;
            std::cout << player->getName() << " has slain the soverign, usurping the dungeon's throne!" << std::endl;
            game_over = true;
        }
    }
    if (!player->isAlive())
    {
        std::cout << std::endl;
        std::cout << "=========== " << player->getName() << " has been slain! ========" << std::endl;
        std::cout << "The ruler of the dungeon continues their reign of terror. Game Over." << std::endl;
        std::cout << "========================================" << std::endl;
    }
}

// TODO: Implement processCommand
// HINTS:
// - Parse command into verb and object
// - Extract first word as verb
// - Rest of line is object
// - Dispatch to appropriate method based on verb:
//   * "go" or "move" → move(object)
//   * "look" or "l" → look()
//   * "attack" or "fight" → attack()
//   * "pickup" or "get" or "take" → pickupItem(object)
//   * "inventory" or "i" → inventory()
//   * "use" → useItem(object)
//   * "equip" or "e" → equip(object)
//   * "stats" → player->displayStats()
//   * "help" or "h" or "?" → help()
//   * "quit" or "exit" → set game_over to true
//
void Game::processCommand(const std::string &command)
{
    std::istringstream iss(command);
    std::string verb;
    iss >> verb;
    std::string object;
    std::getline(iss, object);
    if (!object.empty() && object[0] == ' ')
    {
        object = object.substr(1);
    }

    if (verb == "go" || verb == "move")
    {
        move(object);
    }
    else if (verb == "look" || verb == "l")
    {
        look();
    }
    else if (verb == "attack" || verb == "fight")
    {
        attack();
    }
    else if (verb == "pickup" || verb == "get" || verb == "take" || verb == "pick")
    {
        if (verb == "pick")
        {
            if (object.substr(0, 3) == "up ")
            {
                object = object.substr(3);
            }
            pickupItem(object);
        }
    }
    else if (verb == "inventory" || verb == "i")
    {
        inventory();
    }
    else if (verb == "use")
    {
        useItem(object);
    }
    else if (verb == "equip" || verb == "e")
    {
        equip(object);
    }
    else if (verb == "stats")
    {
        player->displayStats();
    }
    else if (verb == "help" || verb == "h" || verb == "?")
    {
        help();
    }
    else if (verb == "quit" || verb == "exit")
    {
        game_over = true;
    }
    else
    {
        std::cout << "Unknown command." << std::endl;
    }
}

// TODO: Implement move
// HINTS:
// - Check if monster blocks path (current_room->hasMonster())
// - If blocked, print message and return
// - Get exit in specified direction
// - If exit exists:
//   - Update current_room
//   - Display new room
//   - Mark as visited
// - Otherwise print error: "You can't go that way!"
//
void Game::move(const std::string &direction)
{
    // TODO: Move to adjacent room
    Room *next_room = current_room->getExit(direction);
    if (current_room->hasMonster())
    {
        std::cout << "The " << current_room->getMonster()->getName() << " blocks your path " << direction << ".\nYou must defeat it first."
                  << std::endl;
    }
    else if (next_room)
    {
        current_room = next_room;
        current_room->display();
        current_room->markVisited();
    }
    else
    {
        std::cout << "You can't go that way!"
                  << std::endl;
    }
}

// TODO: Implement look
// HINTS:
// - Simply display current room
//
void Game::look()
{
    // TODO: Display current room
    current_room->display();
}

// TODO: Implement attack
// HINTS:
// - Check if monster in room
// - If no monster, print message and return
// - If monster present, call combat()
//
void Game::attack()
{
    // TODO: Attack monster in room
    if (current_room->hasMonster())
    {
        combat(current_room->getMonster());
    }
    else
    {
        std::cout << player->getName() << " slashed the air. Nothing happened." << std::endl;
    }
}

// TODO: Implement combat
// HINTS:
// - Print "=== COMBAT BEGINS ==="
// - Combat loop: while both player and monster are alive
//   - Prompt for player action: attack/use <item>/flee
//   - If attack:
//     * Calculate player damage
//     * Monster takes damage
//     * If monster dead:
//       - Print victory
//       - Player gains exp and gold
//       - Get loot from monster
//       - Add loot to current room
//       - Check if Dragon
//       - Clear monster from room
//       - Break from loop
//   - If use:
//     * Extract item name from command
//     * Call player->useItem()
//   - If flee:
//     * Print message and break
//   - Monster turn (if alive):
//     * Print attack message
//     * Calculate monster damage
//     * Player takes damage
// - Print "=== COMBAT ENDS ==="
//
void Game::combat(Monster *monster) // stats, inventory, guard, skills
{
    // TODO: Implement turn-based combat
    std::cout << "============ COMBAT BEGINS =============" << std::endl;
    while (player->isAlive() && monster->isAlive())
    {
        int player_turn = 1;
        std::cout << "What should " << player->getName() << " do?" << std::endl;
        std::cout << "> ";
        std::string input;
        std::getline(std::cin, input);
        std::transform(input.begin(), input.end(), input.begin(), ::tolower);

        if (input == "attack")
        {
            monster->takeDamage(player->calculateDamage());
            std::cout << std::endl;
            if (!monster->isAlive())
            {
                std::cout << "The " << monster->getName() << " has been defeated, dropping some gold and loot!." << std::endl;
                player->gainExperience(monster->getExperienceReward());
                player->addGold(monster->getGoldReward());
                std::vector<Item *> loot = monster->dropLoot();
                for (size_t i = 0; i < loot.size(); ++i)
                {
                    Item *item = loot[i];
                    current_room->addItem(item);
                }
                current_room->clearMonster();
                break;
            }
            player_turn--;
        }
        else if (input.substr(0, 3) == "use")
        {
            std::string item_name = input.substr(4);
            player->useItem(item_name);
            player_turn--;
        }
        else if (input == "flee")
        {
            std::cout << player->getName() << " runs away." << std::endl;
            player_turn--;
            break;
        }
        else
        {
            std::cout << player->getName() << " has no clue what you want them to do.\n"
                      << std::endl;
        }

        if (monster->isAlive() && player_turn == 0)
        {
            std::cout << "The " << monster->getName() << " gets ready to move..." << std::endl;
            std::cout << monster->getAttackMessage() << std::endl;
            player->takeDamage(monster->calculateDamage());
            std::cout << std::endl;
        }
    }
    std::cout << "============= COMBAT ENDS ==============" << std::endl;
}

// TODO: Implement pickupItem
// HINTS:
// - Get item from current room
// - If exists:
//   - Add to player inventory
//   - Remove from room (ownership transfer!)
// - Otherwise print error
//
void Game::pickupItem(const std::string &item_name)
{
    // TODO: Pick up item from room
    Item *item = current_room->getItem(item_name);
    if (item)
    {
        player->addItem(item);
        current_room->removeItem(item_name);
    }
    else
    {
        std::cout << "There is no such item in this room..." << std::endl;
    }
}

// TODO: Implement inventory
//
void Game::inventory()
{
    // TODO: Display player inventory
    player->displayInventory();
}

// TODO: Implement useItem
// HINTS:
// - Call player->useItem(item_name)
//
void Game::useItem(const std::string &item_name)
{
    // TODO: Use item from inventory
    player->useItem(item_name);
}

// TODO: Implement equip
// HINTS:
// - Get item from player inventory
// - Check if item exists
// - Check item type:
//   - If "Weapon": call player->equipWeapon()
//   - If "Armor": call player->equipArmor()
//   - Otherwise: print error (can't equip consumables)
//
void Game::equip(const std::string &item_name)
{
    // TODO: Equip weapon or armor
    Item *item = player->getItem(item_name);
    if (!item)
    {
        std::cout << "You don't possess this item." << std::endl;
        return;
    }
    if (item->getType() == "Weapon")
    {
        player->equipWeapon(item_name);
        std::cout << player->getName() << " has equipped " << item->getName() << "." << std::endl;
    }
    else if (item->getType() == "Armor")
    {
        player->equipArmor(item_name);
        std::cout << player->getName() << " has equipped " << item->getName() << "." << std::endl;
    }
    else
    {
        std::cout << "You can't equip consumables." << std::endl;
    }
}

// TODO: Implement help
// HINTS:
// - Print all available commands with descriptions
// - Format nicely with headers
// - Commands:
//   * go <direction> - Move
//   * look - Look around
//   * attack - Attack monster
//   * pickup <item> - Pick up item
//   * inventory - Show inventory
//   * use <item> - Use consumable
//   * equip <item> - Equip weapon/armor
//   * stats - Show character stats
//   * help - Show this help
//   * quit - Exit game
//
void Game::help()
{
    // TODO: Display help message
    std::cout << std::endl;
    std::cout << "============== Commands ===============" << std::endl;
    std::cout << "go <direction> - Move" << std::endl;
    std::cout << "look - Look around" << std::endl;
    std::cout << "attack - Attack monster" << std::endl;
    std::cout << "pickup <item> - Pick up item" << std::endl;
    std::cout << "inventory - Show inventory" << std::endl;
    std::cout << "use <item> - Use consumable" << std::endl;
    std::cout << "equip <item> - Equip weapon/armor" << std::endl;
    std::cout << "stats - Show player stats" << std::endl;
    std::cout << "help - Show this help" << std::endl;
    std::cout << "quit - Exit game" << std::endl;
    std::cout << "========================================" << std::endl;
}
