#include "pch.h"
#include "Dungeon.h"
#include "Item.h"
#include "Tutorial.h"
#include "Shop.h"
#include "Stats.h"
#include "Player.h"
#include <iostream>

int main() {

	//startTutorial();
	Monster monster{ Monster::slime, Stats{ 1, 20, 20, 0, 2, 60, 10 }, Monster::StatusEffect::ns };
	Dungeon dungeon{ monster, 1, 2 };
	ShopItems ShopItems{
{ getRandomItem(), getRandomRarity(dungeon.floor()), getRandomAttribute() },
{ getRandomItem(), getRandomRarity(dungeon.floor()), getRandomAttribute() },
{ getRandomItem(), getRandomRarity(dungeon.floor()), getRandomAttribute() },
{ getRandomItem(), getRandomRarity(dungeon.floor()), getRandomAttribute() },
{ getRandomItem(), getRandomRarity(dungeon.floor()), getRandomAttribute() },
{ getRandomItem(), getRandomRarity(dungeon.floor()), getRandomAttribute() }
	};
	Player player(Stats{ 1, 100, 100, 0, 3, 70, 20 }, 0, 100, 100, 12,
		Item{ Item::Type::sword, Item::Rarity::common, Item::Attribute::ignited },
		Item{ Item::Type::nt, Item::Rarity::nr, Item::Attribute::na });
	// Stats: level, currentHealth, maxHealth, defense, damage, hitChance, critChance
	// Player: exp, nextLevelUp, currentMana, maxMana, gold, equippedWeapon1,equippedWeapon2


	for (int i{ 1 }; i <= 10; ++i) {

		//initiateShopPhase(ShopItems, player);
		
		if (startDungeon(dungeon, player))
			continue;
		else
			break;
	}
	return 0;
}