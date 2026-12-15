#include "pch.h"
#include "Player.h"
#include "Item.h"
#include "Dungeon.h"
#include "Stats.h"
#include <cmath>

Player::Player(Stats stats, int exp, int currentMana, int maxMana, int gold,
    Item equippedWeapon1, Item equippedWeapon2)
    : m_stats{ stats }
    , m_exp{ exp }
    , m_currentMana{ currentMana }
    , m_maxMana{ maxMana }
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

bool Player::levelUp() {

    if (exp() >= nextLevelUp()) {

        setLevel(level() + 1);
        setExp(exp() - nextLevelUp());

        setMaxHealth(maxHealth() + 10);
        setDamage(damage() + 2);
        setDefense(defense() + 2);

        return true;
    }
    else
        return false;
}

bool Player::isHit(int hitChance) const {

    if (Random::get(1, 100) <= hitChance)
        return true;
    else
        return false;
}

bool Player::isCrit(int critChance) const {

    if (Random::get(1, 100) <= critChance)
        return true;
    else
        return false;
}

namespace {

    constexpr int calculateRarityHeal(Item::Rarity rarity) {

        using enum Item::Rarity;

        switch (rarity) {

        case poor:
            return 15;
        case common:
            return 25;
        case uncommon:
            return 40;
        case rare:
            return 65;
        case epic:
            return 80;
        case legendary:
            return 100;
        default:
            return 25;
        }
    }

    constexpr int calculateRarityMana(Item::Rarity rarity) {

        using enum Item::Rarity;

        switch (rarity) {

        case poor:
            return 15;
        case common:
            return 25;
        case uncommon:
            return 40;
        case rare:
            return 65;
        case epic:
            return 80;
        case legendary:
            return 100;
        default:
            return 25;
        }
    }

    constexpr int calculateRarityDamage(Item::Rarity rarity, int damage) {

        using enum Item::Rarity;

        switch (rarity) {

        case poor:
            return static_cast<int>(std::lround(damage * 0.8));
        case common:
            return static_cast<int>(std::lround(damage * 1.0));
        case uncommon:
            return static_cast<int>(std::lround(damage * 1.2));
        case rare:
            return static_cast<int>(std::lround(damage * 1.5));
        case epic:
            return static_cast<int>(std::lround(damage * 2.0));
        case legendary:
            return static_cast<int>(std::lround(damage * 3.0));
        default:
            return damage;
        }
    }

    constexpr double calculateRarityBoost(Item::Rarity rarity) {

        using enum Item::Rarity;

        switch (rarity) {

        case poor:      return 1.2;
        case common:    return 1.5;
        case uncommon:  return 1.8;
        case rare:      return 2.0;
        case epic:      return 2.5;
        case legendary: return 3.0;
        default:        return 1.0;
        }
    }
}

int Player::calculateDamage(Monster& monster, int index, int& attributeCooldown) {

    constexpr int swordDamage{ 10 };
    constexpr int swordHitChance{ 70 };
    constexpr int swordCritChance{ 40 };

    constexpr int shieldDamage{ 4 };
    constexpr int shieldHitChance{ 60 };
    constexpr int shieldCritChance{ 20 };

    constexpr int spearDamage{ 12 };
    constexpr int spearHitChance{ 40 };
    constexpr int spearCritChance{ 80 };

    constexpr int torchDamage{ 5 };
    constexpr int torchHitChance{ 65 };
    constexpr int torchCritChance{ 65 };

    using enum Item::Attribute;

    Item::Attribute attribute{ equippedWeaponAttribute(index) };

    int damage{ m_stats.damage };
    int hitChance{ m_stats.hitChance };
    int critChance{ m_stats.critChance };

    using enum Item::Type;

    switch (equippedWeaponType(index)) {

    case sword:
        damage += swordDamage;
        hitChance = swordHitChance;
        critChance = swordCritChance;
        break;
    case shield:
        damage += shieldDamage;
        hitChance = shieldHitChance;
        critChance = shieldCritChance;
        break;
    case spear:
        damage += spearDamage;
        hitChance = spearHitChance;
        critChance = spearCritChance;
        break;
    case torch:
        damage += torchDamage;
        hitChance = torchHitChance;
        critChance = torchCritChance;
        break;
    // the player is hitting the enemy with their fists, hence:
    default:
        damage = this->damage();
        hitChance = this->hitChance();
        critChance = this->critChance();
        break;
    }

    damage = calculateRarityDamage(equippedWeaponRarity(index), damage);

    if (attribute != neverMiss && !isHit(hitChance)) {

        std::cout << "You missed!\n";
        return 0;
    }

    if (attribute == alwaysCrit)
        damage *= 2;
    else if (isCrit(critChance)) {

        damage *= 2;
        std::cout << "You critted!\n";
    }

    if (damageBoost() > 1.0) {

        damage = static_cast<int>(std::lround(damage * damageBoost()));
        setTurnsLeftForDamageBoost(turnsLeftForDamageBoost() - 1);
    }

    if (attribute != neverMiss && attribute != alwaysCrit)
        calculateAttribute(monster, damage, index, attributeCooldown);

    damage -= monster.defense();
    if (damage <= 0)
        damage = 0;
    std::cout << "You did " << damage << " damage\n";

    return damage;
}

void Player::calculateAttribute(Monster& monster, int damage, int index,
    int& attributeCooldown) {

    using enum Item::Attribute;

    Item::Attribute attribute{ equippedWeaponAttribute(index) };

    if (attribute == na)
        return;
    if (attributeCooldown > 0)
        return;
    
    if (attribute == ignited)
        monster.setStatus(Monster::StatusEffect::ignited);
    else if (attribute == frozen)
        monster.setStatus(Monster::StatusEffect::frozen);

    else if (attribute == lifesteal) {

        setCurrentHealth(currentHealth() + std::round(damage * 0.2));
        if (currentHealth() > maxHealth())
            setCurrentHealth(maxHealth());
    }
    else if (attribute == manaRegen) {

        setCurrentMana(currentMana() + std::round(damage * 0.2));
        if (currentMana() > maxMana())
            setCurrentMana(maxMana());
    }

    attributeCooldown = 3;
}

void Player::attack(Monster& monster, int index, int& attributeCooldown) {

    monster.setCurrentHealth(monster.currentHealth() - calculateDamage(monster,
        index, attributeCooldown));
    if (turnsLeftForDefenseBoost() == 0) {

        setDefenseBoost(1.0);
        return;
    }
    if (turnsLeftForDamageBoost() == 0) {

        setDamageBoost(1.0);
        return;
    }
}

ActionResult Player::usePotion(int index) {

    using enum Item::Type;
    using enum ActionResult;

    switch (potionType(index)) {

    case healthPotion:
        if (currentHealth() == maxHealth()) {

            std::cout << "You already have max health. Please use a different potion.\n";
            return cancelled;
        }

        setCurrentHealth(currentHealth() + calculateRarityHeal(
            potionRarity(index)));

        if (currentHealth() > maxHealth())
            setCurrentHealth(maxHealth());

        setPotion(index, Item{ Item::Type::nt, Item::Rarity::nr, Item::Attribute::na });

        return na;
    case manaPotion:
        if (currentMana() == maxMana()) {

            std::cout << "You already have max mana. Please use a different potion.\n";
            return cancelled;
        }

        setCurrentMana(currentMana() + calculateRarityMana(
            potionRarity(index)));

        if (currentMana() > maxMana())
            setCurrentMana(maxMana());

        setPotion(index, Item{ Item::Type::nt, Item::Rarity::nr, Item::Attribute::na });

        return na;
    case defensePotion:
        if (turnsLeftForDefenseBoost() > 0) {

            // not allowing stacking
            std::cout << "You already have a defense buff active. Please use a different potion.\n";
            return cancelled;
        }

        if (turnsLeftForDamageBoost() > 0)
            setTurnsLeftForDamageBoost(turnsLeftForDamageBoost() - 1);

        setDefenseBoost(calculateRarityBoost(potionRarity(index)));
        setTurnsLeftForDefenseBoost(3);

        setPotion(index, Item{ Item::Type::nt, Item::Rarity::nr, Item::Attribute::na });

        return na;
    case damagePotion:
        if (turnsLeftForDamageBoost() > 0) {

            // not allowing stacking
            std::cout << "You already have a damage buff active. Please use a different potion.\n";
            return cancelled;
        }
        if (turnsLeftForDefenseBoost() > 0)
            setTurnsLeftForDefenseBoost(turnsLeftForDefenseBoost() - 1);

        setDamageBoost(calculateRarityBoost(potionRarity(index)));
        setTurnsLeftForDamageBoost(3);

        setPotion(index, Item{ Item::Type::nt, Item::Rarity::nr, Item::Attribute::na });

        return na;
    default:
        std::cout << "The default case in Player::usePotion() was triggered. You probably forgot to put in a case for a new potion\n";
        return na;
    }
}