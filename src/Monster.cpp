#include "Monster.h"
#include <iostream>

// ============================================================================
// Base Monster class
// ============================================================================

// TODO: Implement Monster constructor
// HINTS:
// - MUST call Character base constructor
// - Initialize experience_reward and gold_reward
// - Loot table starts empty automatically
//
Monster::Monster(const std::string &name, int hp, int attack, int defense,
                 int exp_reward, int gold_reward)
    : Character(name, hp, attack, defense),
      experience_reward(exp_reward), gold_reward(gold_reward)
{
}

// TODO: Implement Monster destructor
// HINTS:
// - Deallocate any allocated memory
// - Loop through loot_table vector and delete each Item*
// - Clear the vector after deleting items
//
Monster::~Monster()
{
    // Delete all items in loot table
    for (int i = 0; i < (int)loot_table.size(); i++)
    {
        delete loot_table[i];
    }
    loot_table.clear();
}

// TODO: Override displayStats
// HINTS:
// - Show monster name and HP
// - Format: "MonsterName [HP: current/max]"
// - Keep it simple - monsters don't need detailed stats display
//
void Monster::displayStats() const
{
    std::cout << getName() << " [HP: " << getCurrentHP() << "/" << getMaxHP() << "]" << std::endl;
}

// TODO: Implement addLoot
// HINTS:
// - Check if item pointer is not NULL
// - Add item to loot_table vector using push_back()
//
void Monster::addLoot(Item *item)
{
    if (item)
    {
        loot_table.push_back(item);
    }
}

// TODO: Implement dropLoot
// HINTS:
// - Create a copy of the loot_table vector
// - Clear the original loot_table (transfer ownership to caller!)
// - Return the copy
// - This is important: caller now owns the items and must delete them
//
std::vector<Item *> Monster::dropLoot()
{
    // TODO: Return loot and transfer ownership
    std::vector<Item *> dropped_loot = loot_table;
    loot_table.clear();
    return dropped_loot;
}

// TODO: Implement getAttackMessage (base version)
// HINTS:
// - Return default attack message
// - Format: "MonsterName attacks!"
// - Use getName() to get monster's name
//
std::string Monster::getAttackMessage() const
{
    // TODO: Return attack message
    return getName() + " attacks!";
}

// ============================================================================
// Goblin - Weak but common enemy
// ============================================================================

// TODO: Implement Goblin constructor
// HINTS:
// - Call Monster constructor with these stats:
//   * Name: "Goblin"
//   * HP: 30
//   * Attack: 5
//   * Defense: 2
//   * Experience: 10
//   * Gold: 5
// - Add a small potion to loot table
// - Example: addLoot(new Consumable("Small Potion", "Restores 10 HP", 10));
//
Goblin::Goblin()
    : Monster("Goblin", 30, 5, 2, 10, 5)
{
    // TODO: Add loot items
    addLoot(new Consumable("Small Potion", "Restores 10 HP", 10));
}

// TODO: Override getAttackMessage for Goblin
// HINTS:
// - Return goblin-specific attack message
// - Example: "The goblin swipes at you with its rusty dagger!"
//
std::string Goblin::getAttackMessage() const
{
    // TODO: Return goblin attack message
    return "The goblin swipes at you with its rusty dagger!";
}

// ============================================================================
// Skeleton - Undead warrior
// ============================================================================

// TODO: Implement Skeleton constructor
// HINTS:
// - Call Monster constructor with these stats:
//   * Name: "Skeleton"
//   * HP: 40
//   * Attack: 8
//   * Defense: 4
//   * Experience: 20
//   * Gold: 10
// - Add an old sword to loot table
//
Skeleton::Skeleton()
    : Monster("Skeleton", 40, 8, 4, 20, 10)
{
    // TODO: Add loot items
    addLoot(new Weapon("Old Sword", "This must have been used by the skeleton while alive", 4));
}

// TODO: Override getAttackMessage for Skeleton
// HINTS:
// - Return skeleton-specific attack message
// - Example: "The skeleton rattles its bones and slashes with a sword!"
//
std::string Skeleton::getAttackMessage() const
{
    // TODO: Return skeleton attack message
    return "The skeleton rattles its bones and slashes with a sword!"; // REPLACE THIS
}

// ============================================================================
// Dragon - Boss enemy with special ability
// ============================================================================

// TODO: Implement Dragon constructor
// HINTS:
// - Call Monster constructor with these stats:
//   * Name: "Dragon"
//   * HP: 150
//   * Attack: 20
//   * Defense: 10
//   * Experience: 100
//   * Gold: 50
// - Add legendary loot:
//   * Dragon Slayer sword (damage +10)
//   * Dragon Scale Armor (defense +8)
//   * Greater Health Potion (heals 100 HP)
//
Dragon::Dragon()
    : Monster("Dragon", 150, 20, 10, 100, 50)
{
    // Add legendary loot items
    addLoot(new Weapon("Dragon Slayer Sword", "A sword forged in the blood of the slain dragon", 10));
    addLoot(new Armor("Dragon Scale Armor", "Scales torn off the hide of the conquered dragon", 8));
    addLoot(new Consumable("Greater Health Potion", "Heals 100 HP", 100));
}

// TODO: Override getAttackMessage for Dragon
// HINTS:
// - Return dragon-specific attack message
// - Example: "The dragon breathes fire at you!"
//
std::string Dragon::getAttackMessage() const
{
    // TODO: Return dragon attack message
    return "The dragon breathes fire at you!";
}

// TODO: Override calculateDamage for Dragon
// HINTS:
// - Call Monster::calculateDamage() to get base damage
// - Add bonus fire damage (+5)
// - Return total damage
// - This makes the dragon hit harder than other monsters!
//
int Dragon::calculateDamage() const
{
    // TODO: Calculate damage with fire bonus
    return getAttack() + 5;
}
