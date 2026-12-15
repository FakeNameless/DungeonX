#include "pch.h"
#include "Shop.h"
#include "InputValidation.h"
#include "Item.h"
#include "Player.h"
#include "Random.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <string>
#include <iostream>

ShopItems::ShopItems(Item item1, Item item2, Item item3, Item item4, Item item5,
	Item item6)
	: m_item1{ item1 }
	, m_item2{ item2 }
	, m_item3{ item3 }
	, m_item4{ item4 }
	, m_item5{ item5 }
	, m_item6{ item6 }
{
}

constexpr int calculatePrice(Item::Type item, Item::Rarity rarity, Item::Attribute attribute,
	bool isSell) {

	constexpr int priceOfSword{ 10 };
	constexpr int priceOfShield{ 8 };
	constexpr int priceOfSpear{ 12 };
	constexpr int priceOfTorch{ 5 };
	constexpr int priceOfHealthPotion{ 5 };
	constexpr int priceOfManaPotion{ 8 };
	constexpr int priceOfDefensePotion{ 8 };
	constexpr int priceOfDamagePotion{ 10 };
	constexpr int priceOfSlimeBall{ 3 };
	constexpr int priceOfBone{ 5 };
	constexpr int priceOfOrcTooth{ 8 };
	constexpr int priceOfOgreSkin{ 12 };
	constexpr int priceOfCyclopsEye{ 15 };
	constexpr int priceOfDragonScale{ 20 };
	constexpr int priceOfDragonWing{ 50 };

	int price{};

	using enum Item::Type;

	switch (item) {

	case sword:			price = priceOfSword; break;
	case shield:		price = priceOfShield; break;
	case spear:			price = priceOfSpear; break;
	case torch:			price = priceOfTorch; break;
	case healthPotion:  price = priceOfHealthPotion; break;
	case manaPotion:    price = priceOfManaPotion; break;
	case defensePotion: price = priceOfDefensePotion; break;
	case damagePotion:  price = priceOfDamagePotion; break;
	case slimeBall:		price = priceOfSlimeBall; break;
	case bone:			price = priceOfBone; break;
	case orcTooth:		price = priceOfOrcTooth; break;
	case ogreSkin:		price = priceOfOgreSkin; break;
	case cyclopsEye:	price = priceOfCyclopsEye; break;
	case dragonScale:	price = priceOfDragonScale; break;
	case dragonWing:	price = priceOfDragonWing; break;
	}

	using enum Item::Rarity;

	switch (rarity) {

	case poor:
        price = static_cast<int>(std::lround(price * 0.8));
		break;
	case common:
		price = static_cast<int>(std::lround(price * 1.0));
		break;
	case uncommon:
		price = static_cast<int>(std::lround(price * 1.2));
		break;
	case rare:
		price = static_cast<int>(std::lround(price * 1.5));
		break;
	case epic:
		price = static_cast<int>(std::lround(price * 2.0));
		break;
	case legendary:
		price = static_cast<int>(std::lround(price * 3.0));
		break;
	default:
		break;
	}

	if ((item != torch) && (item != healthPotion) && (item != manaPotion)
		&& (item != defensePotion) && (item != damagePotion)
		&& (attribute != Item::Attribute::na))
		price = static_cast<int>(std::lround(price * 1.2));

	if (isSell)
		price = static_cast<int>(std::lround(price * 0.8));

	return price;
}

Item::Type getRandomItem() {

	int randomNumber{ Random::get(1, 7) }; // change to 8 when the magic system is complete

	using enum Item::Type;

	switch (randomNumber) {

	case 1: return  sword;
	case 2: return  shield;
	case 3: return  spear;
	case 4: return  torch;
	case 5: return  healthPotion;
	//case 6: return  manaPotion;
	case 6: return  defensePotion;
	case 7: return  damagePotion;
	default: return sword;
	}
}

Item::Rarity getRandomRarity(int floor) {

	int randomNumber{ Random::get(1,100) };
	int poorChance{ 60 };
	int commonChance{ 30 };
	int uncommonChance{ 10 };
	int rareChance{ 0 };
	int epicChance{ 0 };
	int legendaryChance{ 0 };

	if (floor == 3) {

		poorChance = 50;
		commonChance = 30;
		uncommonChance = 15;
		rareChance = 5;
	}
	else if (floor > 3 && floor <= 5) {

		poorChance = 0;
		commonChance = 60;
		uncommonChance = 20;
		rareChance = 12;
		epicChance = 5;
		legendaryChance = 3;

	}
	else if (floor > 5 && floor <= 7) {
		poorChance = 0;
		commonChance = 20;
		uncommonChance = 30;
		rareChance = 35;
		epicChance = 10;
		legendaryChance = 5;
	}
	else if (floor > 7 && floor <= 9) {
		poorChance = 0;
		commonChance = 0;
		uncommonChance = 0;
		rareChance = 40;
		epicChance = 50;
		legendaryChance = 10;
	}
	else if (floor == 10) {
		poorChance = 0;
		commonChance = 0;
		uncommonChance = 0;
		rareChance = 0;
		epicChance = 30;
		legendaryChance = 70;
	}

	using enum Item::Rarity;

	// there's definitely a better way to do this but I'm way too stupid to figure that out
	// if-else chain to make it more likely to get better gear as the game progresses
	if (randomNumber <= poorChance) return poor;
	else if (randomNumber <= (commonChance + poorChance)) return common;
	else if (randomNumber <= (uncommonChance + poorChance
		+ commonChance)) return uncommon;
	else if (randomNumber <= (rareChance + poorChance + commonChance
		+ uncommonChance)) return rare;
	else if (randomNumber <= (epicChance + poorChance + commonChance
		+ uncommonChance + rareChance)) return epic;
	else if (randomNumber <= (legendaryChance + poorChance + commonChance
		+ uncommonChance + rareChance + epicChance))return legendary;
	else
		return common;
}

Item::Attribute getRandomAttribute() {

	int randomNumber{ Random::get(1, 100) };

	using enum Item::Attribute;

	if		(randomNumber <= 65) return na;         // 65% chance of no attribute
	else if (randomNumber <= 70) return doubleHit;  // 5% chance for each of the attributes
	else if (randomNumber <= 75) return neverMiss;
	else if (randomNumber <= 80) return alwaysCrit;
	else if (randomNumber <= 85) return ignited;
	else if (randomNumber <= 90) return frozen;
	else if (randomNumber <= 100) return lifesteal; // set this to 95 when magic system
	//else						 return manaRegen;
}

namespace {

	void selectWeaponReplacementSlot(int index, ShopItems& items, const Item& item,
		Player& player, int price) {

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

			if (slotChoice == 0)
				break;

			if (player.equippedWeaponType(slotChoice) == Item::Type::nt) {

				std::cout << "That weapon slot is empty\n";
				continue;
			}

			else {

				player.setGold(player.gold() +
					calculatePrice(player.equippedWeaponType(slotChoice),
					player.equippedWeaponRarity(slotChoice),
					player.equippedWeaponAttribute(slotChoice), true));
				player.setGold(player.gold() - price);
				player.setEquippedWeapon(slotChoice, Item{ item.type, item.rarity,
					item.attribute });
				items.setItemSoldState(index, true);
				break;
			}
		}
	}

	void selectPotionReplacementSlot(int index, ShopItems& items, const Item& item,
		Player& player, int price) {

		int slotChoice{};

		while (true) {

			std::cout << "Which potion slot would you like to replace? (1-5) (0 to cancel): ";
			std::cin >> slotChoice;

			if (!std::cin || !(slotChoice >= 0 && slotChoice <= 5)) {

				std::cout << "Invalid input. Please a number between 0 and 5.\n";
				std::cin.clear();
				InputValidation::ignoreLine();
				continue;
			}

			if (slotChoice == 0)
				break;

			if (player.potionType(slotChoice) == Item::Type::nt) {

				std::cout << "That weapon slot is empty\n";
				continue;
			}

			else {

				player.setGold(player.gold() + calculatePrice(player.potionType(slotChoice),
					player.potionRarity(slotChoice), Item::Attribute::na, true));
				player.setGold(player.gold() - price);
				player.setPotion(slotChoice, Item{ item.type, item.rarity, item.attribute });
				items.setItemSoldState(index, true);
				break;
			}
		}
	}

	void selectInventoryReplacementSlot(int index, ShopItems& items, const Item& item,
		Player& player, int price) {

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

			if (slotChoice == 0)
				break;

			if (player.inventoryItemType(slotChoice) == Item::Type::nt) {

				std::cout << "That inventory slot is empty\n";
				continue;
			}

			else {

				player.setGold(player.gold() +
					calculatePrice(player.inventoryItemType(slotChoice),
					player.inventoryItemRarity(slotChoice),
					player.inventoryItemAttribute(slotChoice), true));
				player.setGold(player.gold() - price);
				player.setInventoryItem(slotChoice, Item{ item.type, item.rarity,
					item.attribute });
				items.setItemSoldState(index, true);
				break;
			}
		}
	}

	void putPurchasedItemInInventory(int index, ShopItems& items, const Item& item,
		Player& player, int price) {

		for (int i{ 1 }; i <= 12; ++i) {

			if (player.inventoryItemType(i) == Item::Type::nt) {

				player.setGold(player.gold() - price);
				player.setInventoryItem(i, Item{ item.type, item.rarity, item.attribute });
				items.setItemSoldState(index, true);
				return;
			}
		}
		std::cout << "Your inventory is full.\n";

		std::string response{};

		while (true) {

			std::cout << "Would you like to replace one of your items? (yes/no): ";
			std::cin >> response;

			std::transform(response.begin(), response.end(), response.begin(),
				[](unsigned char c) { return std::tolower(c); });

			if (response == "yes") {

				selectInventoryReplacementSlot(index, items, item, player, price);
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

	void putPurchasedPotionInInventory(int index, ShopItems& items, const Item& item,
		Player& player, int price) {

		for (int i{ 1 }; i <= 5; ++i) {

			if (player.potionType(i) == Item::Type::nt) {

				player.setGold(player.gold() - price);
				player.setPotion(i, Item{ item.type, item.rarity, item.attribute });
				items.setItemSoldState(index, true);
				return;
			}
		}
		std::cout << "Your potion slots are full.\n";

		std::string response{};

		while (true) {

			std::cout << "Would you like to replace one of your potions or one of your "
				<< "items in your inventory? (yes/no/inv) : ";
			std::cin >> response;

			std::transform(response.begin(), response.end(), response.begin(),
				[](unsigned char c) { return std::tolower(c); });

			if (response == "yes") {

				player.displayInventory(true);
				selectPotionReplacementSlot(index, items, item, player, price);
				break;
			}
			else if (response == "no")
				break;
			else if (response == "inv") {

				selectInventoryReplacementSlot(index, items, item, player, price);
				break;
			}
			else {

				std::cout << "Invalid response. Please try again\n";
				continue;
			}
		}
	}

	void buyItem(ShopItems& items, Player& player);

	void processBuy(ShopItems& items, const Item& item, Player& player, int index) {

		int price{ calculatePrice(item.type, item.rarity, item.attribute, false) };

		while (true) {

			if (items.itemSoldState(index)) {

				std::cout << "That item is sold out.\n";
				return;
			}

			if (!(player.gold() >= price)) {

				std::cout << "You don't have enough gold to buy this item.\n";
				break;
			}

			if ((item.type == Item::Type::sword || item.type == Item::Type::shield
				|| item.type == Item::Type::spear || item.type == Item::Type::torch)
				&& player.equippedWeaponType(1) == Item::Type::nt) {

				player.setGold(player.gold() - price);
				player.setEquippedWeapon(1, Item{ item.type, item.rarity, item.attribute });
				items.setItemSoldState(index, true);
				break;
			}
			else if ((item.type == Item::Type::sword || item.type == Item::Type::shield
				|| item.type == Item::Type::spear || item.type == Item::Type::torch)
				&& player.equippedWeaponType(2) == Item::Type::nt) {

				player.setGold(player.gold() - price);
				player.setEquippedWeapon(2, Item{ item.type, item.rarity, item.attribute });
				items.setItemSoldState(index, true);
				break;
			}

			if (((item.type == Item::Type::sword || item.type == Item::Type::shield
				|| item.type == Item::Type::spear || item.type == Item::Type::torch)) &&
				(player.equippedWeaponType(1) != Item::Type::nt
					&& player.equippedWeaponType(2) != Item::Type::nt)) {

				std::cout << "Both of your weapon slots are occupied. "
						  <<"Do you want to replace one of them? (yes/no/cancel) "
						  << "(selecting no will still buy the item and place it in your inventory) : ";
				std::string response{};
				std::cin >> response;

				std::transform(response.begin(), response.end(), response.begin(),
					[](unsigned char c) { return std::tolower(c); });

				if (response == "yes") {

					selectWeaponReplacementSlot(index, items, item, player, price);
					break;
				}

				else if (response == "no") {

					putPurchasedItemInInventory(index, items, item, player, price);
					break;
				}
				else if (response == "cancel")
					break;
				else {

					std::cout << "Invalid response. Please try again.\n";
					continue;
				}
			}

			if (item.type == Item::Type::healthPotion || item.type == Item::Type::manaPotion
				|| item.type == Item::Type::defensePotion || item.type == Item::Type::damagePotion)
				putPurchasedPotionInInventory(index, items, item, player, price);
			else
				putPurchasedItemInInventory(index, items, item, player, price);

			break;
		}
	}

	void processSell(Player& player, int index) {

		int price{};

		if (index == 1 || index == 2) {

			if (player.equippedWeaponType(index) == Item::Type::nt) {

				std::cout << "There isn't anything in that slot. Please try again.\n";
				return;
			}

			price = calculatePrice(player.equippedWeaponType(index),
				player.equippedWeaponRarity(index),
				player.equippedWeaponAttribute(index), true);
			player.setGold(player.gold() + price);
			player.setEquippedWeapon(index, Item{ Item::Type::nt, Item::Rarity::nr,
				Item::Attribute::na });

			return;
		}

		if (index > 2 && index <= 7) {

			if (player.potionType(index - 2) == Item::Type::nt) {

				std::cout << "There isn't anything in that slot. Please try again.\n";
				return;
			}

			price = calculatePrice(player.potionType(index - 2),
				player.potionRarity(index - 2), Item::Attribute::na, true);
			player.setGold(player.gold() + price);
			player.setPotion(index - 2, Item{ Item::Type::nt, Item::Rarity::nr,
				Item::Attribute::na });

			return;
		}

		if (index > 7) {

			if (player.inventoryItemType(index - 7) == Item::Type::nt) {

				std::cout << "There isn't anything in that slot. Please try again.\n";
				return;
			}

			price = calculatePrice(player.inventoryItemType(index - 7),
				player.inventoryItemRarity(index - 7),
				player.inventoryItemAttribute(index - 7), true);
			player.setGold(player.gold() + price);
			player.setInventoryItem(index - 7, Item{ Item::Type::nt, Item::Rarity::nr,
				Item::Attribute::na });

			return;
		}
	}

	void buyItem(ShopItems& items, Player& player) {

		int choice{};

		while (true) {

			std::cout << "Which item would you like to buy? (1-6) (0 to cancel): ";
			std::cin >> choice;

			if (!std::cin || choice < 0 || choice > 6) {

				std::cout << "Invalid input. Please enter a number between 0 and 6.\n";
				std::cin.clear();
				InputValidation::ignoreLine();
				continue;
			}
			if (choice == 0)
				break;

			processBuy(items, items.item(choice), player, choice);
			break;
		}
	}

	void sellItem(ShopItems& items, Player& player) {

		player.displayInventory(true);

		int choice{};

		while (true) {

			std::cout << "Which item would you like to sell? (1-19) (0 to cancel): ";
			std::cin >> choice;

			if (!std::cin || choice < 0 || choice > 19) {

				std::cout << "Invalid input. Please enter a number between 0 and 19.\n";
				std::cin.clear();
				InputValidation::ignoreLine();
				continue;
			}
			if (choice == 0)
				break;

			processSell(player, choice);
			break;
		}
	}

	// path for replacing a weapon with another one from the player's inventory
	void replaceWeapon(int movedIn, int movedOut, Player& player) {

		// movedIn is the inventory item
		// movedOut is the weapon

		using enum Item::Type;

		if (player.inventoryItemType(movedIn) == healthPotion
			|| player.inventoryItemType(movedIn) == manaPotion
			|| player.inventoryItemType(movedIn) == defensePotion
			|| player.inventoryItemType(movedIn) == damagePotion) {

			std::cout << "You can't use a potion as your weapon. Please select a weapon.\n";
			return;
		}

		if (player.equippedWeaponType(movedOut) == nt) {

			player.setEquippedWeapon(movedOut, player.inventoryItem(movedIn));
			player.setInventoryItem(movedIn, Item{ Item::Type::nt, Item::Rarity::nr, Item::Attribute::na });
			return;
		}

		else if (player.equippedWeaponType(movedOut) != nt) {

			for (int i{ 1 }; i <= 2; ++i) {

				if (player.equippedWeaponType(i) == nt) {

					Item originalWeapon{ player.equippedWeapon(movedOut) };
					player.setEquippedWeapon(movedOut, player.inventoryItem(movedIn));
					player.setInventoryItem(movedIn, Item{ Item::Type::nt, Item::Rarity::nr, Item::Attribute::na });
					player.setEquippedWeapon(i, originalWeapon);

					return;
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

					return;
				}
			}

			Item originalWeapon{ player.equippedWeapon(movedOut) };
			player.setEquippedWeapon(movedOut, player.inventoryItem(movedIn));
			player.setInventoryItem(movedIn, originalWeapon);

			return;
		}

		std::cout << "Something went very wrong. There shouldn't have been any way to reach this else block in replaceWeapon\n";
	}

	// path for replacing a potion with another one from the player's inventory
	void replacePotion(int movedIn, int movedOut, Player& player) {

		// movedIn is the inventory item
		// movedOut is the potion

		using enum Item::Type;

		if (!(player.inventoryItemType(movedIn) == healthPotion
			|| player.inventoryItemType(movedIn) == manaPotion
			|| player.inventoryItemType(movedIn) == defensePotion
			|| player.inventoryItemType(movedIn) == damagePotion)) {

			std::cout << "You can't put a weapon into your potion slots. Please select a potion.\n";
			return;
		}

		if (player.potionType(movedOut) == nt) {

			player.setPotion(movedOut, player.inventoryItem(movedIn));
			player.setInventoryItem(movedIn, Item{ Item::Type::nt, Item::Rarity::nr, Item::Attribute::na });

			return;
		}

		else if (player.potionType(movedOut) != nt) {

			for (int i{ 1 }; i <= 5; ++i) {

				if (player.potionType(i) == nt) {

					Item originalPotion{ player.potion(movedOut) };
					player.setPotion(movedOut, player.inventoryItem(movedIn));
					player.setInventoryItem(movedIn, Item{ Item::Type::nt, Item::Rarity::nr, Item::Attribute::na });
					player.setPotion(i, originalPotion);

					return;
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

					return;
				}
			}

			Item originalPotion{ player.potion(movedOut) };
			player.setPotion(movedOut, player.inventoryItem(movedIn));
			player.setInventoryItem(movedIn, originalPotion);
			
			return;
		}

		std::cout << "Something went very wrong. There shouldn't have been any way to reach this else block in replacePotion\n";
	}

	void moveItem(int movedIn, Player& player) {

		int selection{};

		while (true) {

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
				return;

			if (selection == 1 || selection == 2)
				replaceWeapon(movedIn, selection, player);
			else
				replacePotion(movedIn, selection - 2, player);

			break;
		}
	}

	void accessInventory(Player& player) { // definitely should be put in their own separate header but I'm way too lazy to do that rn

		player.displayInventory(false);

		int selection{};
		Item::Type item{};

		while (true) {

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
				break;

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

			moveItem(selection, player);
			break;
		}
	}

	void menu(Player& player) {

		std::string choice{};

		while (true) {

			std::cout << "What would you like to see? (inv): "; // remember to update later
			std::cin >> choice;

			// Lowercase everything in action for upcoming if statement
			std::transform(choice.begin(), choice.end(), choice.begin(),
				[](unsigned char c) { return std::tolower(c); });

			if (choice == "inv") {

				accessInventory(player);
				break;
			}
			else
				std::cout << "Invalid action. Please try again.\n";
		}
	}

	void setUpItems(ShopItems& items) {

		for (int i{ 1 }; i <= 6; ++i) {

			if ((items.itemType(i) == Item::Type::healthPotion)
				|| (items.itemType(i) == Item::Type::manaPotion)
				|| (items.itemType(i) == Item::Type::defensePotion)
				|| (items.itemType(i) == Item::Type::damagePotion))

				items.setItem(i, Item{ items.itemType(i), items.itemRarity(i),
					Item::Attribute::na });

			else if (items.itemType(i) == Item::Type::torch)

				items.setItem(i, Item{ items.itemType(i), items.itemRarity(i),
					Item::Attribute::ignited });

			items.setItemSoldState(i, false);
		}
	}
}

void displayShop(const ShopItems& items, Player& player) {

	std::cout << '\n';

    constexpr int cellWidth{ 50 };

    // 2. Print each row using the helper function
    printItemRow(items.item(1), items.item(2), items.item(3), cellWidth,
		Item::DisplayMode::shop);
    printItemRow(items.item(4), items.item(5), items.item(6), cellWidth,
		Item::DisplayMode::shop);

    // 3. Print the bottom horizontal border
    printGridBorder(3, cellWidth); 

	// 4. Print how much gold the player has
	std::cout << "Gold: " << player.gold() << '\n' << '\n';
}

void initiateShopPhase(ShopItems& items, Player& player) {

	player.setCurrentHealth(player.maxHealth());
	setUpItems(items);
	std::string action{};

	while (true) {

		displayShop(items, player);

		std::cout << "What would you like to do? (buy/sell/menu/leave): ";
		std::cin >> action;

		std::transform(action.begin(), action.end(), action.begin(),
			[](unsigned char c) { return std::tolower(c); });

		if (action == "buy")
			buyItem(items, player);
		else if (action == "sell")
			sellItem(items, player);
		else if (action == "menu")
			menu(player);
		else if (action == "leave")
			break;
		else
			std::cout << "Invalid action. Please try again.\n";
	}

}