#pragma once

#include <string_view>

struct Item {

    enum class Type {

        nt, // short for "no type"
        sword,
        shield,
        spear,
        torch,
        healthPotion,
        manaPotion,
        defensePotion,
        damagePotion,
        slimeBall,
        bone,
        orcTooth,
        ogreSkin,
        cyclopsEye,
        dragonScale,
        dragonWing,
    };

    enum class Rarity {

        nr, // short for "no rarity"
        poor,
        common,
        uncommon,
        rare,
        epic,
        legendary,
    };

    enum class Attribute {

        na, // short for "no attribute"
        doubleHit,
        neverMiss,
        alwaysCrit,
        ignited,
        frozen,
        lifesteal,
        manaRegen,
    };

    enum DisplayMode {

        inventory,
        sell,
        shop,
    };

    Type type{ Type::nt };
    Rarity rarity{ Rarity::common };
    Attribute attribute{ Attribute::na };
    bool isSold{ false };
};

namespace {

    constexpr std::string_view getTypeString(Item::Type type);
    constexpr std::string_view getRarityString(Item::Rarity rarity);
    constexpr std::string_view getAttributeString(Item::Attribute attribute);
}

void printGridBorder(int columns, int cellWidth, int leftPadding = 0);

void printItemCell(const Item& item, int cellWidth, Item::DisplayMode mode = Item::DisplayMode::inventory);

void printItemRow(const Item& col1, const Item& col2,
    int cellWidth, Item::DisplayMode mode = Item::DisplayMode::inventory, int leftPadding = 0);

void printItemRow(const Item& col1, const Item& col2, const Item& col3,
    int cellWidth, Item::DisplayMode mode = Item::DisplayMode::inventory, int leftPadding = 0);