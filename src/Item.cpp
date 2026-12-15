#include "pch.h"
#include "Item.h"
#include "Shop.h"
#include <string>
#include <string_view>

namespace {

    constexpr std::string_view getTypeString(Item::Type type) {

        using enum Item::Type;

        switch (type) {

        case sword:         return "Sword";
        case shield:        return "Shield";
        case spear:         return "Spear";
        case torch:         return "Torch";
        case healthPotion:  return "Health Potion";
        case manaPotion:	return "Mana Potion";
        case defensePotion: return "Defense Potion";
        case damagePotion:  return "Damage Potion";
        case slimeBall:     return "Slime Ball";
        case bone:          return "Bone";
        case orcTooth:      return "Orc Tooth";
        case ogreSkin:      return "Ogre Skin";
        case cyclopsEye:    return "Cyclops Eye";
        case dragonScale:   return "Dragon Scale";
        case dragonWing:    return "Dragon Wing";
        default:            return "";
        }
    }

    constexpr std::string_view getRarityString(Item::Rarity rarity) {

        using enum Item::Rarity;

        switch (rarity) {

        case poor:      return "Poor";
        case common:    return "Common";
        case uncommon:  return "Uncommon";
        case rare:      return "Rare";
        case epic:      return "Epic";
        case legendary: return "Legendary";
        default:        return "";
        }
    }

    constexpr std::string_view getAttributeString(Item::Attribute attribute) {

        using enum Item::Attribute;

        switch (attribute) {

        case na:         return "";
        case doubleHit:  return "Double Hit";
        case neverMiss:  return "Never Miss";
        case alwaysCrit: return "Always Crit";
        case ignited:    return "Ignited";
        case frozen:     return "Frozen";
        case lifesteal:  return "Lifesteal";
        case manaRegen:  return "Mana Regen";
        default:         return "";
        }
    }
}

void printGridBorder(int columns, int cellWidth, int leftPadding) {

    std::cout << std::string(leftPadding, ' ');

    std::string segment{ "+" + std::string(cellWidth, '-') };
    for (int i = 0; i < columns; ++i) {
        std::cout << segment;
    }
    std::cout << "+\n";
}

void printItemCell(const Item& item, int cellWidth, Item::DisplayMode mode) {

    std::string_view typeStr{ getTypeString(item.type) };

    if (typeStr.empty()) {
        std::cout << "|" << std::string(cellWidth, ' ');
        return;
    }

    std::string_view rarityStr{ getRarityString(item.rarity) };
    std::string_view attrStr{ getAttributeString(item.attribute) };

    // Build "{rarity} {type} ({attribute})"
    std::string leftText{ rarityStr };
    if (!leftText.empty())
        leftText += " ";

    leftText += typeStr;

    if (!attrStr.empty())
        leftText += " (" + std::string(attrStr) + ")";

    // Format right-side tag based on the current display mode
    std::string rightTag{};
    if (mode == Item::DisplayMode::sell) {
        int sellPrice{ calculatePrice(item.type, item.rarity, item.attribute, true)};
        rightTag = "(Sell: " + std::to_string(sellPrice) + " gold)";
    }
    else if (mode == Item::DisplayMode::shop) {
        rightTag = item.isSold
            ? "[SOLD OUT]"
            : "(" + std::to_string(calculatePrice(item.type, item.rarity, item.attribute, false)) + " gold)";
    }
    // If mode == Item::DisplayMode::inventory, rightTag stays empty

    int leftWidth{ cellWidth - static_cast<int>(rightTag.length()) };

    std::cout << "|"
              << std::setw(leftWidth) << std::left << leftText
              << rightTag;
}

void printItemRow(const Item& col1, const Item& col2,
    int cellWidth, Item::DisplayMode mode, int leftPadding) {

    printGridBorder(2, cellWidth, leftPadding);
    std::cout << std::string(leftPadding, ' ');
    printItemCell(col1, cellWidth, mode);
    printItemCell(col2, cellWidth, mode);
    std::cout << "|\n";
}

void printItemRow(const Item& col1, const Item& col2, const Item& col3,
    int cellWidth, Item::DisplayMode mode, int leftPadding) {

    printGridBorder(3, cellWidth, leftPadding);
    std::cout << std::string(leftPadding, ' ');
    printItemCell(col1, cellWidth, mode);
    printItemCell(col2, cellWidth, mode);
    printItemCell(col3, cellWidth, mode);
    std::cout << "|\n";
}