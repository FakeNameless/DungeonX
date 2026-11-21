#include "pch.h"
#include "Item.h"
#include "Tutorial.h"
#include "Shop.h"
#include "Player.h"
#include <iostream>

int main() {

	startTutorial();

	ShopItems ShopItems{
{ getRandomItem(), getRandomRarity(), getRandomAttribute() },
{ getRandomItem(), getRandomRarity(), getRandomAttribute() },
{ getRandomItem(), getRandomRarity(), getRandomAttribute() },
{ getRandomItem(), getRandomRarity(), getRandomAttribute() },
{ getRandomItem(), getRandomRarity(), getRandomAttribute() },
{ getRandomItem(), getRandomRarity(), getRandomAttribute() }
	};
	Player player(100, 100, 0, 3, 70, 20, 12, Item{ Item::Type::sword, Item::Rarity::common, Item::Attribute::na },
				  Item{ Item::Type::shield, Item::Rarity::common, Item::Attribute::na }); // currentHealth, maxHealth, defense, damage, hitChance, critChance, gold, equippedWeapon1,equippedWeapon2
	//player.setInventoryItem(1, Item{ Item::Type::healthPotion, Item::Rarity::common, Item::Attribute::na });
	//player.setInventoryItem(2, Item{ Item::Type::healthPotion, Item::Rarity::common, Item::Attribute::na });
	//player.setInventoryItem(3, Item{ Item::Type::healthPotion, Item::Rarity::common, Item::Attribute::na });
	//player.setInventoryItem(4, Item{ Item::Type::healthPotion, Item::Rarity::common, Item::Attribute::na });
	//player.setInventoryItem(5, Item{ Item::Type::healthPotion, Item::Rarity::common, Item::Attribute::na });
	//player.setInventoryItem(6, Item{ Item::Type::healthPotion, Item::Rarity::common, Item::Attribute::na });
	//player.setInventoryItem(7, Item{ Item::Type::healthPotion, Item::Rarity::common, Item::Attribute::na });
	//player.setInventoryItem(8, Item{ Item::Type::healthPotion, Item::Rarity::common, Item::Attribute::na });
	//player.setInventoryItem(9, Item{ Item::Type::healthPotion, Item::Rarity::common, Item::Attribute::na });
	//player.setInventoryItem(10, Item{ Item::Type::healthPotion, Item::Rarity::common, Item::Attribute::na });
	//player.setInventoryItem(11, Item{ Item::Type::healthPotion, Item::Rarity::common, Item::Attribute::na });
	//player.setInventoryItem(12, Item{ Item::Type::healthPotion, Item::Rarity::common, Item::Attribute::na });
	//player.setPotion(1, Item{ Item::Type::healthPotion, Item::Rarity::common, Item::Attribute::na });
	//player.setPotion(2, Item{ Item::Type::healthPotion, Item::Rarity::common, Item::Attribute::na });
	//player.setPotion(3, Item{ Item::Type::healthPotion, Item::Rarity::common, Item::Attribute::na });
	//player.setPotion(4, Item{ Item::Type::healthPotion, Item::Rarity::common, Item::Attribute::na });
	//player.setPotion(5, Item{ Item::Type::healthPotion, Item::Rarity::common, Item::Attribute::na });
	initiateShopPhase(ShopItems, player);

	return 0;
}