#include "pch.h"
#include "Dungeon.h"
#include "InputValidation.h"
#include "Player.h"
#include "Stats.h"
#include <algorithm>
#include <iostream>
#include <cmath>
#include <string>
#include <string_view>


constexpr Monster::Monster(Monster::Type type, Stats stats, Monster::StatusEffect status)
	: m_type{ type }
	, m_stats{stats}
	, m_status{status}
{
}

Dungeon::Dungeon(Monster currentMonster, int floor, int numberOfMonsters)
	: m_currentMonster{ currentMonster }
	, m_floor{ floor }
	, m_numberOfMonsters{ numberOfMonsters }
{
}

bool Monster::isHit() const {

	if (Random::get(1, 100) <= m_stats.hitChance)
		return true;
	else
		return false;
}

bool Monster::isCrit() const {

	if (Random::get(1, 100) <= m_stats.critChance)
		return true;
	else
		return false;
}

namespace {

	// returns a shield's defense based on it's rarity
	constexpr int calculateRarityDefense(Item::Rarity rarity, int defense) {

		using enum Item::Rarity;

		switch (rarity) {

		case poor:      return 2;
		case common:    return 5;
		case uncommon:  return 8;
		case rare:	    return 10;
		case epic:      return 15;
		case legendary: return 25;
		default:		return 0;
		}
	}


	constexpr std::string_view getTypeString(Monster::Type type);
}

int Monster::calculateDamage(Player& player) const {

	if (!Monster::isHit()) {

		std::cout << getTypeString(m_type) << " missed!\n";
		return 0;
	}

	int damage{ m_stats.damage };
	if (Monster::isCrit()) {

		damage *= 2;
		std::cout << getTypeString(m_type) << " critted!\n";
	}

	int playerDefense{ player.defense() };

	if (player.equippedWeaponType(1) == Item::Type::shield)
		playerDefense += calculateRarityDefense(player.equippedWeaponRarity(1), playerDefense);
	else if (player.equippedWeaponType(2) == Item::Type::shield)
		playerDefense += calculateRarityDefense(player.equippedWeaponRarity(2), playerDefense);

	if (player.defenseBoost() > 1.0) {

		playerDefense = static_cast<int>(std::lround(playerDefense * player.defenseBoost()));
		player.setTurnsLeftForDefenseBoost(player.turnsLeftForDefenseBoost() - 1);
	}

	damage -= playerDefense;
	if (damage <= 0)
		damage = 0;

	std::cout << "You took " << damage << " damage\n";

	return damage;
}

void Monster::attack(Player& player) const {

	player.setCurrentHealth(player.currentHealth() - Monster::calculateDamage(player));
}

constexpr int getHealthBarValue(int currentHealth, int maxHealth) {

	if (maxHealth <= 0)
		return 0;

	double normalized{ std::clamp(static_cast<double>(currentHealth) / maxHealth, 0.0, 1.0) };
	return static_cast<int>(std::ceil(normalized * 50));
}

namespace {

	constexpr std::string_view getTypeString(Monster::Type type) {

		using enum Monster::Type;

		switch (type) {

		case slime:	   return "Slime";
		case goblin:   return "Goblin";
		case skeleton: return "Skeleton";
		case orc:	   return "Orc";
		case ogre:	   return "Ogre";
		case cyclops:  return "Cyclops";
		case dragon:   return "Dragon";
		default:	   return "";
		}
	}

	constexpr int getWidth(Monster::Type type) {

		using enum Monster::Type;

		switch (type) {

		case slime:
		case goblin:
		case dragon:
			return 74;
		case skeleton:
		case cyclops:
			return 73;
		case orc:
		case ogre:
			return 75;
		default:
			return 74;
		}
	}

	void displayHealthBar(const Dungeon& dungeon, int healthBarLeft) {

		constexpr int healthBarWidth{ 50 };
		const int healthBarGone{ healthBarWidth - healthBarLeft };

		// used for loops instead of std::setw for performance
		for (int i{ healthBarWidth }; i > 0; --i)
			std::cout << ' ';

		std::cout << '[';
		for (int i{ healthBarLeft }; i > 0; --i)
			std::cout << '=';
		for (int i{ healthBarGone }; i > 0; --i)
			std::cout << '-';
		std::cout << "]\n";

		for (int i{ getWidth(dungeon.currentMonster().type()) }; i > 0; --i)
			std::cout << ' ';
		std::cout << getTypeString(dungeon.currentMonster().type()) << '\n';
	}

	void displayHealthBar(int healthBarLeft) {

		constexpr int healthBarWidth{ 50 };
		const int healthBarGone{ healthBarWidth - healthBarLeft };

		// used for loops instead of std::setw for performance
		for (int i{ healthBarWidth }; i > 0; --i)
			std::cout << ' ';

		std::cout << '[';
		for (int i{ healthBarLeft }; i > 0; --i)
			std::cout << '=';
		for (int i{ healthBarGone }; i > 0; --i)
			std::cout << '-';
		std::cout << "]\n";

		for (int i{ 75 }; i > 0; --i)
			std::cout << ' ';
		std::cout << "You\n";
	}

	ActionResult attack(Player& player, Monster& monster, int attributeCooldown) { // implement the cancel logic

		int index{};

		using enum ActionResult;

		while (true) {

			player.displayInventory(false); // return to this later to display only the weapons
			std::cout << "Select a weapon (1/2) (0 to cancel): ";
			std::cin >> index;

			// should probably make this a function in InputValidation.h/cpp
			if (!std::cin || !(index >= 0 && index <= 2)) {

				std::cout << "Invalid input. Please enter a number between 0 and 2.\n";
				std::cin.clear();
				InputValidation::ignoreLine();
				continue;
			}
			
			if (index == 0)
				return cancelled;
			else {

				player.attack(monster, index, attributeCooldown);
				return na;
			}
		}
	}

	int calculateLevel(Monster& monster, int floor) {

		int randomNumber{ Random::get(1, 100) };

		using enum Monster::Type;

		if (floor == 1)
			return 1;
		else if (floor > 1 && floor <= 2) {

			if (randomNumber <= 50)
				return 2;
			else
				return 3;
		}
		else if (floor > 2 && floor <= 5) {

			switch (monster.type()) {

			case slime:
				if (randomNumber <= 50)
					return 4;
				else
					return 5;
			case goblin:
				if (randomNumber <= 50)
					return 2;
				else
					return 3;
			case skeleton:
				if (randomNumber <= 50)
					return 1;
				else
					return 2;
			default:
				return 3;
			}
		}
		else if (floor > 5 && floor <= 7) {

			switch (monster.type()) {

			case orc:
				if (randomNumber <= 34)
					return 2;
				else if (randomNumber > 33 && randomNumber <= 67)
					return 3;
				else
					return 4;
			case ogre:
				if (randomNumber <= 34)
					return 1;
				else if (randomNumber > 33 && randomNumber <= 67)
					return 2;
				else
					return 3;
			}
		}
		else {

			switch (monster.type()) {

			case cyclops:
				if (randomNumber <= 50)
					return 4;
				else
					return 5;
			case dragon:
				if (randomNumber <= 50)
					return 5;
				else
					return 6;
			}
		}

		return 5;
	}

	void configureMonster(Dungeon& dungeon, int floor) {
		
		using enum Monster::Type;
		int randomNumber{ Random::get(1, 100) };

		if (floor == 1)
			dungeon.setCurrentMonster(Monster{});
		else if (floor > 1 && floor <= 3) {

			if (randomNumber <= 60)
				dungeon.setCurrentMonster(Monster{});
			else
				dungeon.setCurrentMonster(Monster{ Monster::goblin,
					Stats{ calculateLevel(dungeon.currentMonster(), floor),
					30, 30, 2, 5, 65, 10}, Monster::StatusEffect::ns});
		}
		else if (floor > 3 && floor <= 5) {

			if (randomNumber <= 60)
				dungeon.setCurrentMonster(Monster{ Monster::goblin,
					Stats{ calculateLevel(dungeon.currentMonster(), floor),
					30, 30, 2, 5, 65, 10 }, Monster::StatusEffect::ns });
			else
				dungeon.setCurrentMonster(Monster{ Monster::skeleton,
					Stats{ calculateLevel(dungeon.currentMonster(), floor),
					45, 45, 3, 7, 70, 15 }, Monster::StatusEffect::ns });
		}
		else if (floor > 5 && floor <= 7) {

			if (randomNumber <= 50)
				dungeon.setCurrentMonster(Monster{ Monster::orc,
					Stats{ calculateLevel(dungeon.currentMonster(), floor),
					70, 70, 10, 20, 60, 20 }, Monster::StatusEffect::ns });
			else
				dungeon.setCurrentMonster(Monster{ Monster::ogre,
					Stats{ calculateLevel(dungeon.currentMonster(), floor),
					80, 80, 15, 15, 50, 15 }, Monster::StatusEffect::ns });
		}
		else if (floor > 7 && floor <= 9)
			dungeon.setCurrentMonster(Monster{ Monster::cyclops,
				Stats{ calculateLevel(dungeon.currentMonster(), floor),
				100, 100, 20, 25, 65, 20 }, Monster::StatusEffect::ns });
		else
			dungeon.setCurrentMonster(Monster{ Monster::dragon,
				Stats{ calculateLevel(dungeon.currentMonster(), floor),
				150, 150, 30, 35, 70, 25 }, Monster::StatusEffect::ns });
	}

	void setNumberOfMonsters(Dungeon& dungeon, int floor) {

		if (floor <= 2)
			dungeon.setNumberOfMonsters(2);
		else if (floor > 2 && floor <= 5)
			dungeon.setNumberOfMonsters(3);
		else if (floor > 5 && floor <= 10)
			dungeon.setNumberOfMonsters(4);
		else
			dungeon.setNumberOfMonsters(3);
	}

	int calculateDroppedGold(Monster& monster, Player& player) {

		int gold{};

		using enum Monster::Type;

		switch (monster.type()) {

		case slime:    gold = Random::get(2, 3); break;
		case goblin:   gold = Random::get(3, 5); break;
		case skeleton: gold = Random::get(4, 7); break;
		case orc:      gold = Random::get(6, 9); break;
		case ogre:	   gold = Random::get(8, 11); break;
		case cyclops:  gold = Random::get(10, 12); break;
		case dragon:   gold = Random::get(40, 60); break;
		}

		// it ignores level 1 monsters and subtracts 1 so that
		// they don't give a 10% boost and mess up the gold drop
		if (monster.level() == 1)
			return gold;
		else
			return static_cast<int>(std::lround(gold * ((monster.level() - 1) / 10.0)));
	}

	int calculateDroppedExp(Monster& monster, Player& player) {

		int exp{};

		using enum Monster::Type;

		switch (monster.type()) {

		case slime:    exp = Random::get(5, 10); break;
		case goblin:   exp = Random::get(8, 15); break;
		case skeleton: exp = Random::get(12, 20); break;
		case orc:      exp = Random::get(15, 25); break;
		case ogre:	   exp = Random::get(20, 30); break;
		case cyclops:  exp = Random::get(30, 50); break;
		case dragon:   exp = Random::get(100, 200); break;
		}

		// it ignores level 1 monsters and subtracts 1 so that
		// they don't give a 10% boost and mess up the exp drops
		if (monster.level() == 1)
			return exp;
		else
			return static_cast<int>(std::lround(exp * ((monster.level() - 1) / 10.0)));
	}

	Item::Type getRandomDrop(Monster::Type type) {

		using enum Monster::Type;
		using enum Item::Type;

		int randomNumber{ Random::get(1, 100) };

		switch (type) {

		case slime:
			return slimeBall;
		case goblin:
			if (randomNumber <= 85)
				return sword;
			else
				return orcTooth;
		case skeleton:
			if (randomNumber <= 60)
				return bone;
			else
				return shield;
		case orc:
			if (randomNumber <= 80)
				return orcTooth;
			else
				return sword;
		case ogre:
			if (randomNumber <= 80)
				return ogreSkin;
			else
				return spear;
		case cyclops:
			if (randomNumber <= 80)
				return cyclopsEye;
			else
				return torch;
		case dragon:
			if (randomNumber <= 90)
				return dragonScale;
			else
				return dragonWing;
		default:
			return slimeBall;
		}
	}

	Item::Rarity calculateDropRarity(Monster& monster) {

		int randomNumber{ Random::get(1, 100) };

		using enum Monster::Type;
		using enum Item::Rarity;

		// it ignores level 1 monsters and subtracts 1 so that
		// they don't give a 10% boost and mess up the probabilities
		if (monster.level() > 1)
			randomNumber = static_cast<int>(std::lround
			(randomNumber * (monster.level() - 1) / 10.0));

		switch (monster.type()) {

		case slime:
			if (randomNumber <= 50)
				return poor;
			else
				return common;
		case goblin:
			if (randomNumber <= 50)
				return poor;
			else
				return common;
		case skeleton:
			if (randomNumber <= 70)
				return common;
			else
				return rare;
		case orc:
			if (randomNumber <= 50)
				return common;
			else
				return rare;
		case ogre:
			if (randomNumber <= 70)
				return rare;
			else
				return epic;
		case cyclops:
			if (randomNumber <= 50)
				return rare;
			else
				return epic;
		case dragon:
			if (randomNumber <= 70)
				return epic;
			else
				return legendary;
		default:
			return common;
		}
	}

	Item::Attribute calculateDropAttribute(Monster& monster, Item::Type type) {

		using enum Item::Type;
		using enum Item::Attribute;

		switch (type) {

		case sword:
		case shield:
		case spear:
		case torch:
			return getRandomAttribute();
		case slimeBall:
		case bone:
		case orcTooth:
		case ogreSkin:
		case cyclopsEye:
		case dragonScale:
		case dragonWing:
		default:
			return na;
		}
	}

	// here so that more can be added if needed
	void setUpDungeon(Dungeon& dungeon) {

		setNumberOfMonsters(dungeon, dungeon.floor());
	}

	void selectWeaponReplacementSlot(const Item& drop, Player& player) {

		int slotChoice{};
		
		while (true) {

			player.displayInventory(true);

			std::cout << "Which weapon slot would you like to replace? (1 or 2) (0 to cancel): ";
			std::cin >> slotChoice;

			if (!std::cin || !(slotChoice >= 0 && slotChoice <= 2)) {

				std::cout << "Invalid input. Please enter a number between 0 and 2.\n";
				std::cin.clear();
				InputValidation::ignoreLine();
				continue;
			}

			if (player.equippedWeaponType(slotChoice) == Item::Type::nt) {

				std::cout << "That weapon slot is empty.\n";
				continue;
			}

			if (slotChoice == 0)
				break;

			else {

				player.setEquippedWeapon(slotChoice, Item{ drop.type, drop.rarity,
					drop.attribute });
				break;
			}
		}
	}

	void selectInventoryReplacementSlot(const Item& drop, Player& player) {

		int slotChoice{};

		while (true) {

			player.displayInventory(true);

			std::cout << "Which inventory slot would you like to replace? (1-12) (0 to cancel): ";
			std::cin >> slotChoice;

			if (!std::cin || !(slotChoice >= 0 && slotChoice <= 12)) {

				std::cout << "Invalid input. Please a number between 0 and 12.\n";
				std::cin.clear();
				InputValidation::ignoreLine();
				continue;
			}

			if (player.inventoryItemType(slotChoice) == Item::Type::nt) {

				std::cout << "That inventory slot is empty.\n";
				continue;
			}

			if (slotChoice == 0)
				break;

			else {

				player.setInventoryItem(slotChoice, drop);
				break;
			}
		}
	}

	void putDropInInventory(Monster& monster, Player& player) {

		Item::Type dropType{ getRandomDrop(monster.type()) };
		Item drop{ dropType, calculateDropRarity(monster), calculateDropAttribute(monster, dropType)};

		for (int i{ 1 }; i <= 12; ++i) {

			if (player.inventoryItemType(i) == Item::Type::nt) {

				player.setInventoryItem(i, drop);
				return;
			}
		}

		std::cout << "Your inventory is full.\n";

		std::string response{};

		using enum Item::Type;

		while (true) {

			if (dropType == sword || dropType == shield || dropType == spear
				|| dropType == torch) {

				std::string response{};
				std::cout << "Would you like to replace one of your items in your inventory or weapons? (inv, weapon, no): ";
				std::cin >> response;

				std::transform(response.begin(), response.end(), response.begin(),
					[](unsigned char c) { return std::tolower(c); });

				if (response == "inv") {

					selectInventoryReplacementSlot(drop, player);
					break;
				}
				else if (response == "weapon") {

					selectWeaponReplacementSlot(drop, player);
					break;
				}
				else if (response == "no")
					break;
				else {

					std::cout << "Invalid response. Please try again\n";
				}
			}

			std::cout << "Would you like to replace one of your items? (yes/no): ";
			std::cin >> response;

			std::transform(response.begin(), response.end(), response.begin(),
				[](unsigned char c) { return std::tolower(c); });

			if (response == "yes") {

				selectInventoryReplacementSlot(drop, player);
				break;
			}
			else if (response == "no")
				break;
			else {

				std::cout << "Invalid response. Please try again\n";
				continue;
			}
		}
	}

	void calculateAttributeEffect(Monster::StatusEffect statusEffect, Monster& monster,
		Player& player, int& attributeCooldown) {

		if (attributeCooldown > 0)
			--attributeCooldown;

		using enum Monster::StatusEffect;

		switch (statusEffect) {

		case ignited:
			if (attributeCooldown == 0) {

				int damage{ static_cast<int>(std::lround(monster.maxHealth() / 10.0)) };
				monster.setCurrentHealth(monster.currentHealth() - damage);
				std::cout << getTypeString(monster.type()) << " took " << damage << " damage from the flames!\n";
				monster.setStatus(ns);
				attributeCooldown = 3;
			}

			break;
		case frozen:
			if (attributeCooldown == 0)
				attributeCooldown = 3;
			break;
		}

		if (attributeCooldown < 0) // safeguard
			attributeCooldown = 3;
	}

	constexpr std::string_view getDropString(Item::Type drop) {

		using enum Item::Type;

		switch (drop) {

		case sword:         return "Sword";
		case shield:        return "Shield";
		case spear:         return "Spear";
		case torch:         return "Torch";
		case slimeBall:     return "Slime Ball";
		case bone:          return "Bone";
		case orcTooth:      return "Orc Tooth";
		case ogreSkin:      return "Ogre Skin";
		case cyclopsEye:    return "Cyclops Eye";
		case dragonScale:   return "Dragon Scale";
		case dragonWing:    return "Dragon Wing";
		default:            return "???";
		}
	}

	ActionResult processAttack(Monster& monster, Player& player) {

		static int attributeCooldown{ 0 };

		using enum ActionResult;

		if (attack(player, monster, attributeCooldown) == cancelled)
			return cancelled;

		calculateAttributeEffect(monster.status(), monster, player, attributeCooldown);

		if (monster.currentHealth() <= 0) {

			std::cout << "You defeated the " << getTypeString(monster.type()) << "!\n";

			int goldEarned{ calculateDroppedGold(monster, player) };
			player.setGold(player.gold() + goldEarned);
			std::cout << "You earned " << goldEarned << " gold.\n";

			int expEarned{ calculateDroppedExp(monster, player) };
			player.setExp(player.exp() + expEarned);
			std::cout << "You earned " << expEarned << " exp.\n";
			if (player.levelUp()) {

				std::cout << "You leveled up to level " << player.level() << " !\n";
				player.setNextLevelUp(player.nextLevelUp() + 15);
			}

			Item drop{ getRandomDrop(monster.type()) };
			std::cout << "You got x1 " << getDropString(drop.type) << '\n';
			putDropInInventory(monster, player);

			return survived;
		}

		if (monster.status() != Monster::StatusEffect::frozen) {

			monster.attack(player);
			if (player.currentHealth() <= 0) {

				std::cout << "You have fallen.\n";
				return died;
			}
		}
		else
			monster.setStatus(Monster::StatusEffect::ns);

		return na;
	}

	ActionResult processUsePotion(int index, Player& player, Monster& monster) {

		using enum ActionResult;

		if (player.usePotion(index) == cancelled)
			return cancelled;
		
		monster.attack(player);
		if (player.currentHealth() <= 0) {

			std::cout << "You have fallen.\n";
			return died;
		}
		else
			return survived;
	}

	ActionResult usePotion(Dungeon& dungeon, Player& player) {

		player.displayInventory(false);

		int selection{};

		while (true) {

			using enum ActionResult;

			std::cout << "Select which one you'd like to use (1-5) (0 to cancel): ";
			std::cin >> selection;

			if (!std::cin || !(selection >= 0 && selection <= 5)) {

				std::cout << "Invalid input. Please enter a number between 0 and 5.\n";
				std::cin.clear();
				InputValidation::ignoreLine();
				continue;
			}

			if (selection == 0)
				return cancelled;

			if (player.potionType(selection) == Item::Type::nt) {

				std::cout << "There is nothing in that slot. Please pick a different one.\n";
				continue;
			}

			return processUsePotion(selection, player, dungeon.currentMonster());
		}
	}

	// path for replacing a weapon with another one from the player's inventory
	ActionResult replaceWeapon(int movedIn, int movedOut, Monster& monster, Player& player) {

		// movedIn is the inventory item
		// movedOut is the weapon

		using enum ActionResult;
		using enum Item::Type;

		if (player.inventoryItemType(movedIn) == healthPotion
			|| player.inventoryItemType(movedIn) == manaPotion
			|| player.inventoryItemType(movedIn) == defensePotion
			|| player.inventoryItemType(movedIn) == damagePotion) {

			std::cout << "You can't use a potion as your weapon. Please select a weapon.\n";
			return cancelled;
		}

		if (player.equippedWeaponType(movedOut) == nt) {

			player.setEquippedWeapon(movedOut, player.inventoryItem(movedIn));
			player.setInventoryItem(movedIn, Item{ Item::Type::nt, Item::Rarity::nr, Item::Attribute::na });

			monster.attack(player);
			if (player.currentHealth() <= 0) {

				std::cout << "You have fallen.\n";
				return died;
			}
			else
				return survived;
		}

		else if (player.equippedWeaponType(movedOut) != nt) {

			for (int i{ 1 }; i <= 2; ++i) {

				if (player.equippedWeaponType(i) == nt) {

					Item originalWeapon{ player.equippedWeapon(movedOut) };
					player.setEquippedWeapon(movedOut, player.inventoryItem(movedIn));
					player.setInventoryItem(movedIn, Item{ Item::Type::nt, Item::Rarity::nr, Item::Attribute::na });
					player.setEquippedWeapon(i, originalWeapon);

					monster.attack(player);
					if (player.currentHealth() <= 0) {

						std::cout << "You have fallen.\n";
						return died;
					}
					else
						return survived;
				}
			}

			for (int i{ 1 }; i <= 12; ++i) {

				if (player.inventoryItemType(i) == nt) {

					Item originalWeapon{ player.equippedWeapon(movedOut) };
					player.setEquippedWeapon(movedOut, player.inventoryItem(movedIn));
					player.setInventoryItem(i, originalWeapon);
					player.setInventoryItem(movedIn, Item{ Item::Type::nt, Item::Rarity::nr, Item::Attribute::na });

					if (i != movedIn)
						player.setInventoryItem(movedIn, Item{ Item::Type::nt, Item::Rarity::nr, Item::Attribute::na });
					else
						player.setInventoryItem(i, originalWeapon);

					monster.attack(player);
					if (player.currentHealth() <= 0) {

						std::cout << "You have fallen.\n";
						return died;
					}
					else
						return survived;
				}
			}

			Item originalWeapon{ player.equippedWeapon(movedOut) };
			player.setEquippedWeapon(movedOut, player.inventoryItem(movedIn));
			player.setInventoryItem(movedIn, originalWeapon);

			monster.attack(player); // todo: implement this thing as a function
			if (player.currentHealth() <= 0) {

				std::cout << "You have fallen.\n";
				return died;
			}
			else
				return survived;
		}

	std::cout << "Something went very wrong. There shouldn't have been any way to reach this else block in replaceWeapon\n";
	return na;
	}

	// path for replacing a potion with another one from the player's inventory
	ActionResult replacePotion(int movedIn, int movedOut, Monster& monster, Player& player) {

		// movedIn is the inventory item
		// movedOut is the potion

		using enum ActionResult;
		using enum Item::Type;

		if (!(player.inventoryItemType(movedIn) == healthPotion
			|| player.inventoryItemType(movedIn) == manaPotion
			|| player.inventoryItemType(movedIn) == defensePotion
			|| player.inventoryItemType(movedIn) == damagePotion)) {

			std::cout << "You can't put a weapon into your potion slots. Please select a potion.\n";
			return cancelled;
		}

		if (player.potionType(movedOut) == nt) {

			player.setPotion(movedOut, player.inventoryItem(movedIn));
			player.setInventoryItem(movedIn, Item{ Item::Type::nt, Item::Rarity::nr, Item::Attribute::na });

			monster.attack(player);
			if (player.currentHealth() <= 0) {

				std::cout << "You have fallen.\n";
				return died;
			}
			else
				return survived;
		}

		else if (player.potionType(movedOut) != nt) {

			for (int i{ 1 }; i <= 5; ++i) {

				if (player.potionType(i) == nt) {

					Item originalPotion{ player.potion(movedOut) };
					player.setPotion(movedOut, player.inventoryItem(movedIn));
					player.setInventoryItem(movedIn, Item{ Item::Type::nt, Item::Rarity::nr, Item::Attribute::na });
					player.setPotion(i, originalPotion);

					monster.attack(player);
					if (player.currentHealth() <= 0) {

						std::cout << "You have fallen.\n";
						return died;
					}
					else
						return survived;
				}
			}

			for (int i{ 1 }; i <= 12; ++i) {

				if (player.inventoryItemType(i) == nt) {

					Item originalPotion{ player.potion(movedOut) };
					player.setPotion(movedOut, player.inventoryItem(movedIn));
					player.setInventoryItem(i, originalPotion);
					player.setInventoryItem(movedIn, Item{ Item::Type::nt, Item::Rarity::nr, Item::Attribute::na });

					if (i != movedIn)
						player.setInventoryItem(movedIn, Item{ Item::Type::nt, Item::Rarity::nr, Item::Attribute::na });
					else
						player.setInventoryItem(i, originalPotion);

					monster.attack(player);
					if (player.currentHealth() <= 0) {

						std::cout << "You have fallen.\n";
						return died;
					}
					else
						return survived;
				}
			}

			Item originalPotion{ player.potion(movedOut) };
			player.setPotion(movedOut, player.inventoryItem(movedIn));
			player.setInventoryItem(movedIn, originalPotion);

			monster.attack(player); // todo: implement this thing as a function
			if (player.currentHealth() <= 0) {

				std::cout << "You have fallen.\n";
				return died;
			}
			else
				return survived;
		}

		std::cout << "Something went very wrong. There shouldn't have been any way to reach this else block in replacePotion\n";
		return na;
	}

	ActionResult moveItem(int movedIn, Monster& monster, Player& player) {

		int selection{};

		while (true) {

			using enum ActionResult;
			using enum Item::Type;

			std::cout << "Where do you want to move the item? (1-7) (0 to cancel): ";
			std::cin >> selection;

			if (!std::cin || !(selection >= 0 && selection <= 7)) {

				std::cout << "Invalid input. Please enter a number between 0 and 7.\n";
				std::cin.clear();
				InputValidation::ignoreLine();
				continue;
			}

			if (selection == 0)
				return cancelled;

			if (selection == 1 || selection == 2)
				return replaceWeapon(movedIn, selection, monster, player);
			else
				return replacePotion(movedIn, selection - 2, monster, player);
		}
	}

	ActionResult accessInventory(Dungeon& dungeon, Player& player) {

		player.displayInventory(false);

		int selection{};
		Item::Type item{};

		while (true) {

			using enum ActionResult;
			using enum Item::Type;

			std::cout << "Select which one you'd like to move (1-12) (0 to cancel): ";
			std::cin >> selection;

			if (!std::cin || !(selection >= 0 && selection <= 12)) {

				std::cout << "Invalid input. Please enter a number between 0 and 12.\n";
				std::cin.clear();
				InputValidation::ignoreLine();
				continue;
			}

			if (selection == 0)
				return cancelled;

			item = player.inventoryItemType(selection);
			if (item == Item::Type::nt) {

				std::cout << "There is nothing in that slot. Please pick a different one.\n";
				continue;
			}

			else if (item == slimeBall || item == bone || item == orcTooth
				|| item == ogreSkin || item == cyclopsEye || item == dragonScale
				|| item == dragonWing) {

				std::cout << "Invalid item. Please pick a weapon or potion.\n";
				continue;
			}

			ActionResult result{moveItem(selection, dungeon.currentMonster(), player)};
			return result;
		}
	}

	bool processFight(Dungeon& dungeon, Player& player) {

		using enum ActionResult;

		Monster& currentMonster{ dungeon.currentMonster() };
		ActionResult result{ cancelled };

		while (currentMonster.currentHealth() > 0 || result == cancelled || result == na) {

			displayHealthBar(dungeon, getHealthBarValue(currentMonster.currentHealth(),
				currentMonster.maxHealth()));
			std::cout << '\n' << '\n' << '\n';
			displayHealthBar(getHealthBarValue(player.currentHealth(), player.maxHealth()));
			std::cout << '\n';

			std::cout << "(attack, potion, inv): ";
			std::string action{};
			std::cin >> action;

			std::transform(action.begin(), action.end(), action.begin(),
				[](unsigned char c) { return std::tolower(c); });

			if (action == "attack") {

				result = processAttack(dungeon.currentMonster(), player);
				if (result == died)
					return false;
			}
			else if (action == "potion") {

				result = usePotion(dungeon, player);
				if (result == died)
					return false;
			}
			else if (action == "inv") {

				result = accessInventory(dungeon, player);
				if (result == died)
					return false;
			}
			else
				std::cout << "Invalid action. Please try again.\n";
		}

		return true;
	}

	static bool initializeFight(Dungeon& dungeon, Player& player) {

		for (int i{ dungeon.numberOfMonsters() }; i > 0; --i) {

			configureMonster(dungeon, dungeon.floor());
			std::cout << "A " << getTypeString(dungeon.currentMonster().type()) << " appeared!\n";
			if (!processFight(dungeon, player))
				return false;
		}

		dungeon.setFloor(dungeon.floor() + 1);
		return true;
	}
}

// a simple helper function that spawns the rest of the functions
bool startDungeon(Dungeon& dungeon, Player& player) {

	setNumberOfMonsters(dungeon, dungeon.floor());

	if (initializeFight(dungeon, player))
		return true;
	else
		return false;
}