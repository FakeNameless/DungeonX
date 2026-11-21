#pragma once

#include "Item.h"
#include "Shop.h"

class Player {

public:

	Player(int currentHealth, int maxHealth, int defense, int damage,
		   int hitChance, int critChance, int gold, Item equippedWeapon1, Item equippedWeapon2);

	int getCurrentHealth() const { return m_currentHealth; }
	int getMaxHealth() const	 { return m_maxHealth; }
	int getDefense() const		 { return m_defense; }
	int getDamage() const		 { return m_damage; }
	int getHitChance() const	 { return m_hitChance; }
	int getCritChance() const	 { return m_critChance; }
	int getGold() const			 { return m_gold; }

	void setCurrentHealth(int health)  { m_currentHealth = health; }
	void setMaxHealth(int health)	   { m_maxHealth = health; }
	void setDefense(int defense)	   { m_defense = defense; }
	void setDamage(int damage)		   { m_damage = damage; }
	void setHitChance(int hitChance)   { m_hitChance = hitChance; }
	void setCritChance(int critChance) { m_critChance = critChance; }
	void setGold(int gold)			   { m_gold = gold; }

	Item::Type getEquippedWeaponType(int index) const {

		switch (index) {

		case 1: return m_equippedWeapon1.type;
		case 2: return m_equippedWeapon2.type;
		default: return m_equippedWeapon1.type;
		}
	}

	Item::Rarity getEquippedWeaponRarity(int index) const {

		switch (index) {

		case 1: return m_equippedWeapon1.rarity;
		case 2: return m_equippedWeapon2.rarity;
		default: return m_equippedWeapon1.rarity;
		}
	}

	Item::Attribute getEquippedWeaponAttribute(int index) const {

		switch (index) {

		case 1: return m_equippedWeapon1.attribute;
		case 2: return m_equippedWeapon2.attribute;
		default: return m_equippedWeapon1.attribute;
		}
	}

	Item::Type getPotionType(int index) const {

		switch (index) {

		case 1: return m_potion1.type;
		case 2: return m_potion2.type;
		case 3: return m_potion3.type;
		case 4: return m_potion4.type;
		case 5: return m_potion5.type;
		default: return m_potion1.type;
		}
	}

	Item::Rarity getPotionRarity(int index) const {

		switch (index) {

		case 1: return m_potion1.rarity;
		case 2: return m_potion2.rarity;
		case 3: return m_potion3.rarity;
		case 4: return m_potion4.rarity;
		case 5: return m_potion5.rarity;
		default: return m_potion1.rarity;
		}
	}

	Item::Type getInventoryItemType(int index) const {

		switch (index) {

		case 1:  return m_inventoryItem1.type;
		case 2:  return m_inventoryItem2.type;
		case 3:  return m_inventoryItem3.type;
		case 4:  return m_inventoryItem4.type;
		case 5:  return m_inventoryItem5.type;
		case 6:  return m_inventoryItem6.type;
		case 7:  return m_inventoryItem7.type;
		case 8:  return m_inventoryItem8.type;
		case 9:  return m_inventoryItem9.type;
		case 10: return m_inventoryItem10.type;
		case 11: return m_inventoryItem11.type;
		case 12: return m_inventoryItem12.type;
		default: return m_inventoryItem1.type;
		}
	}

	Item::Rarity getInventoryItemRarity(int index) const {

		switch (index) {

		case 1:  return m_inventoryItem1.rarity;
		case 2:  return m_inventoryItem2.rarity;
		case 3:  return m_inventoryItem3.rarity;
		case 4:  return m_inventoryItem4.rarity;
		case 5:  return m_inventoryItem5.rarity;
		case 6:  return m_inventoryItem6.rarity;
		case 7:  return m_inventoryItem7.rarity;
		case 8:  return m_inventoryItem8.rarity;
		case 9:  return m_inventoryItem9.rarity;
		case 10: return m_inventoryItem10.rarity;
		case 11: return m_inventoryItem11.rarity;
		case 12: return m_inventoryItem12.rarity;
		default: return m_inventoryItem1.rarity;
		}
	}

	Item::Attribute getInventoryItemAttribute(int index) const {

		switch (index) {

		case 1:  return m_inventoryItem1.attribute;
		case 2:  return m_inventoryItem2.attribute;
		case 3:  return m_inventoryItem3.attribute;
		case 4:  return m_inventoryItem4.attribute;
		case 5:  return m_inventoryItem5.attribute;
		case 6:  return m_inventoryItem6.attribute;
		case 7:  return m_inventoryItem7.attribute;
		case 8:  return m_inventoryItem8.attribute;
		case 9:  return m_inventoryItem9.attribute;
		case 10: return m_inventoryItem10.attribute;
		case 11: return m_inventoryItem11.attribute;
		case 12: return m_inventoryItem12.attribute;
		default: return m_inventoryItem1.attribute;
		}
	}

	void setEquippedWeapon(int index, const Item& weapon) {

		switch (index) {

		case 1: m_equippedWeapon1 = weapon; break;
		case 2: m_equippedWeapon2 = weapon; break;
		}
	}

	void setEquippedWeaponType(int index, Item::Type type) {

		switch (index) {

		case 1: m_equippedWeapon1.type = type; break;
		case 2: m_equippedWeapon2.type = type; break;
		}
	}

	void setEquippedWeaponRarity(int index, Item::Rarity rarity) {

		switch (index) {

		case 1: m_equippedWeapon1.rarity = rarity; break;
		case 2: m_equippedWeapon2.rarity = rarity; break;
		}
	}

	void setEquippedWeaponAttribute(int index, Item::Attribute attribute) {

		switch (index) {

		case 1: m_equippedWeapon1.attribute = attribute; break;
		case 2: m_equippedWeapon2.attribute = attribute; break;
		}
	}

	void setPotion(int index, const Item& potion) {

		switch (index) {

		case 1: m_potion1 = potion; break;
		case 2: m_potion2 = potion; break;
		case 3: m_potion3 = potion; break;
		case 4: m_potion4 = potion; break;
		case 5: m_potion5 = potion; break;
		}
	}

	void setPotionType(int index, Item::Type type) {

		switch (index) {

		case 1: m_potion1.type = type; break;
		case 2: m_potion2.type = type; break;
		case 3: m_potion3.type = type; break;
		case 4: m_potion4.type = type; break;
		case 5: m_potion5.type = type; break;
		}
	}

	void setPotionRarity(int index, Item::Rarity rarity) {

		switch (index) {

		case 1: m_potion1.rarity = rarity; break;
		case 2: m_potion2.rarity = rarity; break;
		case 3: m_potion3.rarity = rarity; break;
		case 4: m_potion4.rarity = rarity; break;
		case 5: m_potion5.rarity = rarity; break;
		}
	}

	void setInventoryItem(int index, const Item& item) {

		switch (index) {

		case 1:  m_inventoryItem1  = item; break;
		case 2:  m_inventoryItem2  = item; break;
		case 3:  m_inventoryItem3  = item; break;
		case 4:  m_inventoryItem4  = item; break;
		case 5:  m_inventoryItem5  = item; break;
		case 6:  m_inventoryItem6  = item; break;
		case 7:  m_inventoryItem7  = item; break;
		case 8:  m_inventoryItem8  = item; break;
		case 9:  m_inventoryItem9  = item; break;
		case 10: m_inventoryItem10 = item; break;
		case 11: m_inventoryItem11 = item; break;
		case 12: m_inventoryItem12 = item; break;
		}
	}

	void setInventoryItemType(int index, Item::Type type) {

		switch (index) {

		case 1:  m_inventoryItem1.type = type; break;
		case 2:  m_inventoryItem2.type = type; break;
		case 3:  m_inventoryItem3.type = type; break;
		case 4:  m_inventoryItem4.type = type; break;
		case 5:  m_inventoryItem5.type = type; break;
		case 6:  m_inventoryItem6.type = type; break;
		case 7:  m_inventoryItem7.type = type; break;
		case 8:  m_inventoryItem8.type = type; break;
		case 9:  m_inventoryItem9.type = type; break;
		case 10: m_inventoryItem10.type = type; break;
		case 11: m_inventoryItem11.type = type; break;
		case 12: m_inventoryItem12.type = type; break;
		}
	}

	void setInventoryItemRarity(int index, Item::Rarity rarity) {

		switch (index) {

		case 1:  m_inventoryItem1.rarity = rarity; break;
		case 2:  m_inventoryItem2.rarity = rarity; break;
		case 3:  m_inventoryItem3.rarity = rarity; break;
		case 4:  m_inventoryItem4.rarity = rarity; break;
		case 5:  m_inventoryItem5.rarity = rarity; break;
		case 6:  m_inventoryItem6.rarity = rarity; break;
		case 7:  m_inventoryItem7.rarity = rarity; break;
		case 8:  m_inventoryItem8.rarity = rarity; break;
		case 9:  m_inventoryItem9.rarity = rarity; break;
		case 10: m_inventoryItem10.rarity = rarity; break;
		case 11: m_inventoryItem11.rarity = rarity; break;
		case 12: m_inventoryItem12.rarity = rarity; break;
		}
	}

	void setInventoryItemAttribute(int index, Item::Attribute attribute) {

		switch (index) {

		case 1:  m_inventoryItem1.attribute = attribute; break;
		case 2:  m_inventoryItem2.attribute = attribute; break;
		case 3:  m_inventoryItem3.attribute = attribute; break;
		case 4:  m_inventoryItem4.attribute = attribute; break;
		case 5:  m_inventoryItem5.attribute = attribute; break;
		case 6:  m_inventoryItem6.attribute = attribute; break;
		case 7:  m_inventoryItem7.attribute = attribute; break;
		case 8:  m_inventoryItem8.attribute = attribute; break;
		case 9:  m_inventoryItem9.attribute = attribute; break;
		case 10: m_inventoryItem10.attribute = attribute; break;
		case 11: m_inventoryItem11.attribute = attribute; break;
		case 12: m_inventoryItem12.attribute = attribute; break;
		}
	}

	void displayInventory(bool isSellView) const;

private:

	int m_currentHealth{ 100 };
	int m_maxHealth{ 100 };
	int m_defense{ 0 };
	int m_damage{ 3 };
	int m_hitChance{ 70 };
	int m_critChance{ 20 };
	int m_gold{ 12 };

	Item m_equippedWeapon1{Item::Type::sword, Item::Rarity::common, Item::Attribute::na};
	Item m_equippedWeapon2{Item::Type::shield, Item::Rarity::common, Item::Attribute::na};

	Item m_potion1{};
	Item m_potion2{};
	Item m_potion3{};
	Item m_potion4{};
	Item m_potion5{};

	Item m_inventoryItem1{};
	Item m_inventoryItem2{};
	Item m_inventoryItem3{};
	Item m_inventoryItem4{};
	Item m_inventoryItem5{};
	Item m_inventoryItem6{};
	Item m_inventoryItem7{};
	Item m_inventoryItem8{};
	Item m_inventoryItem9{};
	Item m_inventoryItem10{};
	Item m_inventoryItem11{};
	Item m_inventoryItem12{};
};