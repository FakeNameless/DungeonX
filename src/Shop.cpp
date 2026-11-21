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
#include <string_view>
#include <iomanip>
#include <iostream>

ShopItems::ShopItems(Item item1, Item item2, Item item3, Item item4, Item item5, Item item6)
	: m_item1{ item1 }
	, m_item2{ item2 }
	, m_item3{ item3 }
	, m_item4{ item4 }
	, m_item5{ item5 }
	, m_item6{ item6 }
{
}

int calculatePrice(Item::Type item, Item::Rarity rarity, Item::Attribute attribute, bool isSell) {

	constexpr int priceOfSword{ 10 };
	constexpr int priceOfShield{ 8 };
	constexpr int priceOfSpear{ 12 };
	constexpr int priceOfTorch{ 5 };
	constexpr int priceOfHealthPotion{ 5 };
	constexpr int priceOfDefensePotion{ 8 };
	constexpr int priceOfDamagePotion{ 10 };
	constexpr int priceOfManaPotion{ 8 };

	int price{};

	using enum Item::Type;

	switch (item) {

	case sword:			price = priceOfSword; break;
	case shield:		price = priceOfShield; break;
	case spear:			price = priceOfSpear; break;
	case torch:			price = priceOfTorch; break;
	case healthPotion:  price = priceOfHealthPotion; break;
	case defensePotion: price = priceOfDefensePotion; break;
	case damagePotion:  price = priceOfDamagePotion; break;
	case manaPotion:    price = priceOfManaPotion; break;
	}

	using enum Item::Rarity;

	switch (rarity) {

	case poor:
        price = std::round(static_cast<int>(price * 0.8));
		break;
	case common:
		price = std::round(static_cast<int>(price * 1.0));
		break;
	case uncommon:
		price = std::round(static_cast<int>(price * 1.2));
		break;
	case rare:
		price = std::round(static_cast<int>(price * 1.5));
		break;
	case epic:
		price = std::round(static_cast<int>(price * 2.0));
		break;
	case legendary:
		price = std::round(static_cast<int>(price * 3.0));
		break;
	default:
		break;
	}

	if ((item != torch) && (item != healthPotion) && (item != defensePotion) && (item != damagePotion)
		&& (item != manaPotion) && (attribute != Item::Attribute::na))
		price = std::round(static_cast<int>(price * 1.2));

	if (isSell)
		price = std::round(static_cast<int>(price * 0.8));

	return price;
}

const Item::Type& getRandomItem() {

	int randomNumber{ Random::get(1, 8) };

	using enum Item::Type;

	switch (randomNumber) {

	case 1: return  sword;
	case 2: return  shield;
	case 3: return  spear;
	case 4: return  torch;
	case 5: return  healthPotion;
	case 6: return  defensePotion;
	case 7: return  damagePotion;
	case 8: return  manaPotion;
	default: return sword;
	}
}

const Item::Rarity& getRandomRarity() {

	int randomNumber{ Random::get(1,100) };

	using enum Item::Rarity;

	// Will update later to increase the chances of getting better rarities as the player progresses through the game. For now, this is fine.
	if (randomNumber <= 40)		 return  poor;      // 40% chance
	else if (randomNumber <= 70) return  common;	   // 30% chance
	else if (randomNumber <= 85) return  uncommon;  // 15% chance
	else if (randomNumber <= 95) return  rare;	   // 10% chance
	else if (randomNumber <= 98) return  epic;	   // 3% chance
	else						 return  legendary; // 2% chance

}

const Item::Attribute& getRandomAttribute() {

	int randomNumber{ Random::get(1, 100) };

	using enum Item::Attribute;

	if		(randomNumber <= 65) return na;       // 65% chance of no attribute
	else if (randomNumber <= 70) return doubleHit;  // 5% chance for each of the attributes
	else if (randomNumber <= 75) return neverMiss;
	else if (randomNumber <= 80) return alwaysCrit;
	else if (randomNumber <= 85) return ignited;
	else if (randomNumber <= 90) return frozen;
	else if (randomNumber <= 95) return lifesteal;
	else						 return manaRegen;
}

static void selectWeaponReplacementSlot(int index, ShopItems& items, const Item& item, Player& player, int price) {

	int slotChoice{};

	while (true) {

		player.displayInventory(true);

		std::cout << "Which weapon slot would you like to replace? (1 or 2) (0 to cancel): ";
		std::cin >> slotChoice;

		if (player.getEquippedWeaponType(slotChoice) == Item::Type::nt) {

			std::cout << "That weapon slot is empty.\n";
			continue;
		}

		if (!std::cin || !(slotChoice >= 0 && slotChoice <= 2)) {

			std::cout << "Invalid input. Please enter a number between 0 and 2.\n";
			std::cin.clear();
			InputValidation::ignoreLine();
			continue;
		}
		if (slotChoice == 0)
			break;

		else {

			player.setGold(player.getGold() + calculatePrice(player.getEquippedWeaponType(slotChoice),
				player.getEquippedWeaponRarity(slotChoice), player.getEquippedWeaponAttribute(slotChoice), true));
			player.setGold(player.getGold() - price);
			player.setEquippedWeapon(slotChoice, Item{ item.type, item.rarity, item.attribute });
			items.setItemSoldState(index, true);
			break;
		}
	}
}

static void selectPotionReplacementSlot(int index, ShopItems& items, const Item& item, Player& player, int price) {

	int slotChoice{};

	while (true) {

		std::cout << "Which potion slot would you like to replace? (1-5) (0 to cancel): ";
		std::cin >> slotChoice;

		if (player.getPotionType(slotChoice) == Item::Type::nt) {
			std::cout << "That weapon slot is empty.\n";
			continue;
		}

		if (!std::cin || !(slotChoice >= 0 && slotChoice <= 5)) {

			std::cout << "Invalid input. Please a number between 0 and 5.\n";
			std::cin.clear();
			InputValidation::ignoreLine();
			continue;
		}
		if (slotChoice == 0)
			break;

		else {

			player.setGold(player.getGold() + calculatePrice(player.getPotionType(slotChoice),
				player.getPotionRarity(slotChoice), Item::Attribute::na, true));
			player.setGold(player.getGold() - price);
			player.setPotion(slotChoice, Item{ item.type, item.rarity, item.attribute });
			items.setItemSoldState(index, true);
			break;
		}
	}
}

static void selectInventoryReplacementSlot(int index, ShopItems& items, const Item& item, Player& player, int price) {

	int slotChoice{};

	while (true) {

		player.displayInventory(true);

		std::cout << "Which inventory slot would you like to replace? (1-12) (0 to cancel): ";
		std::cin >> slotChoice;

		if (player.getInventoryItemType(slotChoice) == Item::Type::nt) {
			std::cout << "That weapon slot is empty.\n";
			continue;
		}

		if (!std::cin || !(slotChoice >= 0 && slotChoice <= 12)) {

			std::cout << "Invalid input. Please a number between 0 and 12.\n";
			std::cin.clear();
			InputValidation::ignoreLine();
			continue;
		}
		if (slotChoice == 0)
			break;

		else {

			player.setGold(player.getGold() + calculatePrice(player.getInventoryItemType(slotChoice),
				player.getInventoryItemRarity(slotChoice), player.getInventoryItemAttribute(slotChoice), true));
			player.setGold(player.getGold() - price);
			player.setInventoryItem(slotChoice, Item{ item.type, item.rarity, item.attribute });
			items.setItemSoldState(index, true);
			break;
		}
	}
}

static void putPurchasedItemInInventory(int index, ShopItems& items, const Item& item, Player& player, int price) {

	for (int i{ 1 }; i <= 12; ++i) {

		if (player.getInventoryItemType(i) == Item::Type::nt) {

			player.setGold(player.getGold() - price);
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

static void putPurchasedPotionInInventory(int index, ShopItems& items, const Item& item, Player& player, int price) {

	for (int i{ 1 }; i <= 5; ++i) {

		if (player.getPotionType(i) == Item::Type::nt) {

			player.setGold(player.getGold() - price);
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

static void buyItem(ShopItems& items, Player& player);

static void processBuy(ShopItems& items, const Item& item, Player& player, int index) {

	int price{ calculatePrice(item.type, item.rarity, item.attribute, false) };

	while (true) {

		if (items.getItemSoldState(index)) {

			std::cout << "That item is sold out.\n";
			return;
		}

		if (!(player.getGold() >= price)) {

			std::cout << "You don't have enough gold to buy this item.\n";
			break;
		}

		if ((item.type == Item::Type::sword || item.type == Item::Type::shield
		  || item.type == Item::Type::spear || item.type == Item::Type::torch )
		  && player.getEquippedWeaponType(1) == Item::Type::nt) {

			player.setGold(player.getGold() - price);
			player.setEquippedWeapon(1, Item{ item.type, item.rarity, item.attribute });
			items.setItemSoldState(index, true);
			break;
		}
		else if ((item.type == Item::Type::sword || item.type == Item::Type::shield
			  || item.type == Item::Type::spear || item.type == Item::Type::torch)
			  && player.getEquippedWeaponType(2) == Item::Type::nt) {

			player.setGold(player.getGold() - price);
			player.setEquippedWeapon(2, Item{ item.type, item.rarity, item.attribute });
			items.setItemSoldState(index, true);
			break;
		}

		if (((item.type == Item::Type::sword || item.type == Item::Type::shield
			|| item.type == Item::Type::spear || item.type == Item::Type::torch)) && 
			(player.getEquippedWeaponType(1) != Item::Type::nt && player.getEquippedWeaponType(2) != Item::Type::nt)) {

			std::cout << "Both of your weapon slots are occupied. Do you want to replace one of them? (yes/no/cancel) "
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

		if (item.type == Item::Type::healthPotion || item.type == Item::Type::defensePotion
			|| item.type == Item::Type::damagePotion || item.type == Item::Type::manaPotion)
			putPurchasedPotionInInventory(index, items, item, player, price);
		else
			putPurchasedItemInInventory(index, items, item, player, price);

		break;
	}
}

static void processSell(Player& player, int index) {

	int price{};

	if (index == 1 || index == 2) {

		if (player.getEquippedWeaponType(index) == Item::Type::nt) {

			std::cout << "There isn't anything in that slot. Please try again.\n";
			return;
		}

		price = calculatePrice(player.getEquippedWeaponType(index), player.getEquippedWeaponRarity(index), player.getEquippedWeaponAttribute(index), true);
		player.setGold(player.getGold() + price);
		player.setEquippedWeapon(index, Item{ Item::Type::nt, Item::Rarity::nr, Item::Attribute::na });

		return;
	}

	if (index > 2 && index <= 7) {

		if (player.getPotionType(index - 2) == Item::Type::nt) {

			std::cout << "There isn't anything in that slot. Please try again.\n";
			return;
		}

		price = calculatePrice(player.getPotionType(index - 2), player.getPotionRarity(index - 2), Item::Attribute::na, true);
		player.setGold(player.getGold() + price);
		player.setPotion(index - 2, Item{ Item::Type::nt, Item::Rarity::nr, Item::Attribute::na });

		return;
	}

	if (index > 7) {

		if (player.getInventoryItemType(index - 7) == Item::Type::nt) {

			std::cout << "There isn't anything in that slot. Please try again.\n";
			return;
		}

		price = calculatePrice(player.getInventoryItemType(index - 7), player.getInventoryItemRarity(index - 7), player.getInventoryItemAttribute(index - 7), true);
		player.setGold(player.getGold() + price);
		player.setInventoryItem(index - 7, Item{ Item::Type::nt, Item::Rarity::nr, Item::Attribute::na });
		
		return;
	}
}

static void buyItem(ShopItems& items, Player& player) {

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
		
		switch (choice) {
		case 1: processBuy(items, items.getItem(1), player, 1); return;
		case 2: processBuy(items, items.getItem(2), player, 2); return;
		case 3: processBuy(items, items.getItem(3), player, 3); return;
		case 4: processBuy(items, items.getItem(4), player, 4); return;
		case 5: processBuy(items, items.getItem(5), player, 5); return;
		case 6: processBuy(items, items.getItem(6), player, 6); return;
		default:
			std::cout << "Invalid choice. Please try again.\n";
			break;
		}
	}
}

static void sellItem(ShopItems& items, Player& player) {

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

		switch (choice) {
		case 1:  processSell(player, 1); return;
		case 2:  processSell(player, 2); return;
		case 3:  processSell(player, 3); return;
		case 4:  processSell(player, 4); return;
		case 5:  processSell(player, 5); return;
		case 6:  processSell(player, 6); return;
		case 7:  processSell(player, 7); return;
		case 8:  processSell(player, 8); return;
		case 9:  processSell(player, 9); return;
		case 10: processSell(player, 10); return;
		case 11: processSell(player, 11); return;
		case 12: processSell(player, 12); return;
		case 13: processSell(player, 13); return;
		case 14: processSell(player, 14); return;
		case 15: processSell(player, 15); return;
		case 16: processSell(player, 16); return;
		case 17: processSell(player, 17); return;
		case 18: processSell(player, 18); return;
		case 19: processSell(player, 19); return;
		default:
			std::cout << "Invalid choice. Please try again.\n";
			break;
		}
	}
}

static void menu(Player& player) {

	std::string choice{};

	while (true) {

		std::cout << "What would you like to see? (inv): "; // remember to update later
		std::cin >> choice;

		// Lowercase everything in action for upcoming if statement
		std::transform(choice.begin(), choice.end(), choice.begin(),
			[](unsigned char c) { return std::tolower(c); });

		if (choice == "inv") {

			player.displayInventory(false);
			break;
		}
		else
			std::cout << "Invalid action. Please try again.\n";
	}
}

static void setUpItems(ShopItems& items) {

	for (int i{ 1 }; i <= 6; ++i) {

		if ((items.getItemType(i) == Item::Type::healthPotion)
		|| (items.getItemType(i) == Item::Type::defensePotion)
		|| (items.getItemType(i) == Item::Type::damagePotion)
		|| (items.getItemType(i) == Item::Type::manaPotion))

			items.setItem(i, Item{ items.getItemType(i), items.getItemRarity(i), Item::Attribute::na });

		else if (items.getItemType(i) == Item::Type::torch)

			items.setItem(i, Item{ items.getItemType(i), items.getItemRarity(i), Item::Attribute::ignited });

		items.setItemSoldState(i, false);
	}
}

void displayShop(ShopItems& items, Player& player) {

	std::cout << '\n';

    constexpr int cellWidth{ 50 };

    // 2. Print each row using the helper function
    printItemRow(items.getItem(1), items.getItem(2), items.getItem(3), cellWidth, Item::DisplayMode::shop);
    printItemRow(items.getItem(4), items.getItem(5), items.getItem(6), cellWidth, Item::DisplayMode::shop);

    // 3. Print the bottom horizontal border
    printGridBorder(3, cellWidth); 

	// 4. Print how much gold the player has
	std::cout << "Gold: " << player.getGold() << '\n' << '\n';
}

void initiateShopPhase(ShopItems& items, Player& player) {

	setUpItems(items);
	std::string action{};

	while (true) {

		displayShop(items, player);

		std::cout << "What would you like to do? (buy/sell/leave/menu): ";
		std::cin >> action;

		std::transform(action.begin(), action.end(), action.begin(),
			[](unsigned char c) { return std::tolower(c); });

		if (action == "buy")
			buyItem(items, player);
		else if (action == "sell")
			sellItem(items, player);
		else if (action == "leave")
			break;
		else if (action == "menu")
			menu(player);
		else
			std::cout << "Invalid action. Please try again.\n";
	}

}