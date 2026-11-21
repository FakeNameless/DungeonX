#include "pch.h"
#include "Player.h"
#include "Item.h"

Player::Player(int currentHealth, int maxHealth, int defense, int damage,
               int hitChance, int critChance, int gold, Item equippedWeapon1, Item equippedWeapon2)
	: m_currentHealth{ currentHealth }
	, m_maxHealth{ maxHealth }
	, m_defense{ defense }
    , m_damage{ damage }
    , m_hitChance{ hitChance }
    , m_critChance{ critChance }
    , m_gold{ gold }
	, m_equippedWeapon1{ equippedWeapon1.type, equippedWeapon1.rarity, equippedWeapon1.attribute }
	, m_equippedWeapon2{ equippedWeapon2.type, equippedWeapon2.rarity, equippedWeapon2.attribute }
{
}

void Player::displayInventory(bool isSellView) const {

    std::cout << '\n';

    Item::DisplayMode mode{ isSellView ? Item::DisplayMode::sell : Item::DisplayMode::inventory };
    constexpr int cellWidth{ 50 };
    constexpr int fullWidth{ 3 * (cellWidth + 1) + 1 }; // Total width of 3 columns (154 chars)
    constexpr int pad2Cols{ (fullWidth - (2 * (cellWidth + 1) + 1)) / 2 }; // 25 spaces

    // 1. Weapons (2 slots, centered)
    std::cout << std::string(pad2Cols, ' ') << "WEAPONS\n";
    printItemRow(m_equippedWeapon1, m_equippedWeapon2, cellWidth, mode, pad2Cols);
    printGridBorder(2, cellWidth, pad2Cols);
    std::cout << '\n';

    // 2. Potions (3 slots top at full width, 2 slots bottom centered)
    std::cout << "POTIONS\n";
    printItemRow(m_potion1, m_potion2, m_potion3, cellWidth, mode);
    printGridBorder(3, cellWidth);
    printItemRow(m_potion4, m_potion5, cellWidth, mode, pad2Cols);
    printGridBorder(2, cellWidth, pad2Cols);
    std::cout << '\n';

    // 3. Inventory (4 rows x 3 columns = 12 slots)
    std::cout << "INVENTORY\n";
    printItemRow(m_inventoryItem1, m_inventoryItem2, m_inventoryItem3, cellWidth, mode);
    printItemRow(m_inventoryItem4, m_inventoryItem5, m_inventoryItem6, cellWidth, mode);
    printItemRow(m_inventoryItem7, m_inventoryItem8, m_inventoryItem9, cellWidth, mode);
    printItemRow(m_inventoryItem10, m_inventoryItem11, m_inventoryItem12, cellWidth, mode);
    printGridBorder(3, cellWidth);
}