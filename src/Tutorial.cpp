#include "pch.h"
#include "Tutorial.h"
#include "InputValidation.h"
#include "Item.h"
#include "Player.h"
#include "Shop.h"
#include "Stats.h"
#include <algorithm>
#include <cctype>
#include <string>

static bool askToStartTutorial() {

	std::cout << "Hello! Welcome to DungeonX!\n";

	while (true) {

		std::cout << "Before you start, would you like to go through the tutorial? (yes, no): ";
		std::string start{};
		std::cin >> start;

		std::transform(start.begin(), start.end(), start.begin(),
			[](unsigned char c) { return std::tolower(c); });

		InputValidation::ignoreLine();

		if (start == "yes")
			return true;
		else if (start == "no")
			return false;

		std::cout << "Invalid input. Please enter yes or no.\n";
	}
}

void startTutorial() {

	if (askToStartTutorial()) {

		std::cout << '\n';
		std::cout << "When you first enter the game, you'll be given 12 gold. "
				  << "And then you'll immediately enter a shop.\n";
		std::cout << "After you enter the shop, you'll be able to pick and choose "
				  << "which items (if any at all) you want to buy.\n";
		std::cout << "It'll look something like this:\n";

		ShopItems tutorialShopItems{
		{ Item::Type::sword, Item::Rarity::poor, Item::Attribute::doubleHit },
		{ Item::Type::shield, Item::Rarity::common, Item::Attribute::alwaysCrit },
		{ Item::Type::spear, Item::Rarity::uncommon, Item::Attribute::frozen },
		{ Item::Type::torch, Item::Rarity::rare, Item::Attribute::ignited },
		{ Item::Type::healthPotion, Item::Rarity::epic, Item::Attribute::na },
		{ Item::Type::damagePotion, Item::Rarity::legendary, Item::Attribute::na }
		};

		Player tutorialPlayer(Stats{ 1, 100, 100, 0, 3, 70, 20 }, 0, 100 ,100, 12,
			Item{ Item::Type::sword, Item::Rarity::common, Item::Attribute::na },
			Item{ Item::Type::shield, Item::Rarity::common, Item::Attribute::na });
		// Stats: level, currentHealth, maxHealth, defense, damage, hitChance, critChance
		// Player: exp, nextLevelUp, currentMana, maxMana, gold, equippedWeapon1,equippedWeapon2

		displayShop(tutorialShopItems, tutorialPlayer);

		std::cout << "Let's go over the different types of items you'll encounter in the shop.\n";
		std::cout << "There are two types of items: weapons, and potions.\n";
		std::cout << "Weapons are used to increase your damage output, while potions are used to "
				  << "increase your survivability, boost your damage or restore your mana.\n";
		std::cout << "Weapons can be equipped in one of two slots, while potions can be equipped in one of three.\n";
		std::cout << "Weapons and potions also have different rarities, which will affect their stats.\n";
		std::cout << "Weapons can also have different attributes, which will give them special effects.\n";
		std::cout << "Now, let's go over the different weapon types.\n";
		std::cout << '\n';
		std::cout << "Swords are a balanced weapon, with decent damage, crit chance and hit chance.\n";
		std::cout << "Shields are a defensive weapon, with low damage but give high defense."
				  << "If you have a shield equipped, you will take less damage from enemies automatically.\n";
		std::cout << "Spears are a weapon with moderate damage, with a high crit chance but have a low chance of hitting.\n";
		std::cout << "Torches are a special type of weapon. They are guaranteed to have the \"Ignited\" attribute.\n";
		std::cout << '\n';
		std::cout << "After you leave the shop, you will head into a dungeon.\n";
		std::cout << "In there, you will start fighting monsters.\n";
		std::cout << "From these monsters, you'll get gold and loot with which "
				  << "you can either equip on yourself or sell it at the next shop "
				  << "you encounter.\n";
		std::cout << "And that's basically all there is to it. Happy hunting!\n";
	}
}