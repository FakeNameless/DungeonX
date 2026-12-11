#pragma once

#include "Item.h"
#include "Random.h"
#include "Stats.h"
#include "Shop.h"

enum class ActionResult;

class Monster;

class Player {

public:
	
	enum class StatusEffect {

		ns,
		defenseBoosted,
		damageBoosted,
	};

	Player(Stats stats, int exp, int currentMana, int maxMana, int gold,
		Item equippedWeapon1, Item equippedWeapon2);

	constexpr const Stats& getStats() const		 { return m_stats; }
	constexpr int exp() const						 { return m_exp; }
	constexpr int nextLevelUp() const				 { return m_nextLevelUp; }
	constexpr int level() const					 { return m_stats.level; }
	constexpr int currentHealth() const			 { return m_stats.currentHealth; }
	constexpr int maxHealth() const				 { return m_stats.maxHealth; }
	constexpr int defense() const					 { return m_stats.defense; }
	constexpr int damage() const					 { return m_stats.damage; }
	constexpr int hitChance() const				 { return m_stats.hitChance; }
	constexpr int critChance() const				 { return m_stats.critChance; }
	constexpr int currentMana() const			 { return m_currentMana; }
	constexpr int maxMana() const				 { return m_maxMana; }
	constexpr int gold() const					 { return m_gold; }
	constexpr double defenseBoost() const			 { return m_defenseBoost; }
	constexpr double damageBoost() const			 { return m_damageBoost; }
	constexpr int turnsLeftForDefenseBoost() const { return m_turnsLeftForDefenseBoost; }
	constexpr int turnsLeftForDamageBoost() const	 { return m_turnsLeftForDamageBoost; }


	constexpr void setStats(const Stats& stats)		    { m_stats = stats; }
	constexpr void setExp(int exp)						{ m_exp = exp; }
	constexpr void setNextLevelUp(int nextLevelUp)	    { m_nextLevelUp = nextLevelUp; }
	constexpr void setLevel(int level)				    { m_stats.level = level; }
	constexpr void setCurrentHealth(int currentHealth)    { m_stats.currentHealth = currentHealth; }
	constexpr void setMaxHealth(int maxHealth)		    { m_stats.maxHealth = maxHealth; }
	constexpr void setDefense(int defense)			    { m_stats.defense = defense; }
	constexpr void setDamage(int damage)				    { m_stats.damage = damage; }
	constexpr void setHitChance(int hitChance)		    { m_stats.hitChance = hitChance; }
	constexpr void setCritChance(int critChance)		    { m_stats.critChance = critChance; }
	constexpr void setCurrentMana(int currentMana)	    { m_currentMana = currentMana; }
	constexpr void setMaxMana(int maxMana)			    { m_maxMana = maxMana; }
	constexpr void setGold(int gold)				        { m_gold = gold; }
	constexpr void setDefenseBoost(double defenseBoost)   { m_defenseBoost = defenseBoost; }
	constexpr void setDamageBoost(double damageBoost)	    { m_damageBoost = damageBoost; }
	constexpr void setTurnsLeftForDefenseBoost(int turns) { m_turnsLeftForDefenseBoost = turns; }
	constexpr void setTurnsLeftForDamageBoost(int turns)  { m_turnsLeftForDamageBoost = turns; }

	constexpr const Item& equippedWeapon(int index) const {

		switch (index) {

		case 1:  return m_equippedWeapon1;
		case 2:  return m_equippedWeapon2;
		default: return m_equippedWeapon1;
		}
	}

	constexpr Item::Type equippedWeaponType(int index) const {

		switch (index) {

		case 1:  return m_equippedWeapon1.type;
		case 2:  return m_equippedWeapon2.type;
		default: return m_equippedWeapon1.type;
		}
	}

	constexpr Item::Rarity equippedWeaponRarity(int index) const {

		switch (index) {

		case 1:  return m_equippedWeapon1.rarity;
		case 2:  return m_equippedWeapon2.rarity;
		default: return m_equippedWeapon1.rarity;
		}
	}

	constexpr Item::Attribute equippedWeaponAttribute(int index) const {

		switch (index) {

		case 1:  return m_equippedWeapon1.attribute;
		case 2:  return m_equippedWeapon2.attribute;
		default: return m_equippedWeapon1.attribute;
		}
	}

	constexpr const Item& potion(int index) const {

		switch (index) {

		case 1:  return m_potion1;
		case 2:  return m_potion2;
		case 3:  return m_potion3;
		case 4:  return m_potion4;
		case 5:  return m_potion5;
		default: return m_potion1;
		}
	}

	constexpr Item::Type potionType(int index) const {

		switch (index) {

		case 1:  return m_potion1.type;
		case 2:  return m_potion2.type;
		case 3:  return m_potion3.type;
		case 4:  return m_potion4.type;
		case 5:  return m_potion5.type;
		default: return m_potion1.type;
		}
	}

	constexpr Item::Rarity potionRarity(int index) const {

		switch (index) {

		case 1:  return m_potion1.rarity;
		case 2:  return m_potion2.rarity;
		case 3:  return m_potion3.rarity;
		case 4:  return m_potion4.rarity;
		case 5:  return m_potion5.rarity;
		default: return m_potion1.rarity;
		}
	}

	constexpr const Item& inventoryItem(int index) const {

		switch (index) {

		case 1:   return m_inventoryItem1;
		case 2:   return m_inventoryItem2;
		case 3:   return m_inventoryItem3;
		case 4:   return m_inventoryItem4;
		case 5:   return m_inventoryItem5;
		case 6:   return m_inventoryItem6;
		case 7:   return m_inventoryItem7;
		case 8:   return m_inventoryItem8;
		case 9:   return m_inventoryItem9;
		case 10:  return m_inventoryItem10;
		case 11:  return m_inventoryItem11;
		case 12:  return m_inventoryItem12;
		default:  return m_inventoryItem1;
		}
	}

	constexpr Item::Type inventoryItemType(int index) const {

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

	constexpr Item::Rarity inventoryItemRarity(int index) const {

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

	constexpr Item::Attribute inventoryItemAttribute(int index) const {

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

	constexpr void setEquippedWeapon(int index, const Item& weapon) {

		switch (index) {

		case 1: m_equippedWeapon1 = weapon; break;
		case 2: m_equippedWeapon2 = weapon; break;
		}
	}

	constexpr void setEquippedWeaponType(int index, Item::Type type) {

		switch (index) {

		case 1: m_equippedWeapon1.type = type; break;
		case 2: m_equippedWeapon2.type = type; break;
		}
	}

	constexpr void setEquippedWeaponRarity(int index, Item::Rarity rarity) {

		switch (index) {

		case 1: m_equippedWeapon1.rarity = rarity; break;
		case 2: m_equippedWeapon2.rarity = rarity; break;
		}
	}

	constexpr void setEquippedWeaponAttribute(int index, Item::Attribute attribute) {

		switch (index) {

		case 1: m_equippedWeapon1.attribute = attribute; break;
		case 2: m_equippedWeapon2.attribute = attribute; break;
		}
	}

	constexpr void setPotion(int index, const Item& potion) {

		switch (index) {

		case 1: m_potion1 = potion; break;
		case 2: m_potion2 = potion; break;
		case 3: m_potion3 = potion; break;
		case 4: m_potion4 = potion; break;
		case 5: m_potion5 = potion; break;
		}
	}

	constexpr void setPotionType(int index, Item::Type type) {

		switch (index) {

		case 1: m_potion1.type = type; break;
		case 2: m_potion2.type = type; break;
		case 3: m_potion3.type = type; break;
		case 4: m_potion4.type = type; break;
		case 5: m_potion5.type = type; break;
		}
	}

	constexpr void setPotionRarity(int index, Item::Rarity rarity) {

		switch (index) {

		case 1: m_potion1.rarity = rarity; break;
		case 2: m_potion2.rarity = rarity; break;
		case 3: m_potion3.rarity = rarity; break;
		case 4: m_potion4.rarity = rarity; break;
		case 5: m_potion5.rarity = rarity; break;
		}
	}

	constexpr void setInventoryItem(int index, const Item& item) {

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

	constexpr void setInventoryItemType(int index, Item::Type type) {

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

	constexpr void setInventoryItemRarity(int index, Item::Rarity rarity) {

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

	constexpr void setInventoryItemAttribute(int index, Item::Attribute attribute) {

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

	bool levelUp();

	bool isHit(int hitChance) const;
	bool isCrit(int critChance) const;
	int calculateDamage(Monster& monster, int index, int& attributeCooldown);
	void calculateAttribute(Monster& monster, int damage, int index, int& attributeCooldown);

	void attack(Monster& monster, int index, int& attributeCooldown);
	ActionResult usePotion(int index);

private:

	Stats m_stats{};
	int m_exp{ 0 };
	int m_nextLevelUp{ 20 };
	int m_currentMana{ 100 };
	int m_maxMana{ 100 };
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

	double m_defenseBoost{ 1.0 };
	double m_damageBoost{ 1.0 };
	int m_turnsLeftForDefenseBoost{ 0 };
	int m_turnsLeftForDamageBoost{ 0 };
};