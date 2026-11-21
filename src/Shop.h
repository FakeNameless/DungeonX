#pragma once

#include "Item.h"

class Player;

class ShopItems {

public:

	ShopItems(Item item1, Item item2, Item item3, Item item4, Item item5, Item item6);

	// Just gonna assume the index is in range because I don't know how execptions work yet
	const Item& getItem(int index) const {

		switch (index) {

		case 1: return m_item1;
		case 2: return m_item2;
		case 3: return m_item3;
		case 4: return m_item4;
		case 5: return m_item5;
		case 6: return m_item6;
		default: return m_item1;
		}
	}

	Item::Type getItemType(int index) const {

		switch (index) {

		case 1: return m_item1.type;
		case 2: return m_item2.type;
		case 3: return m_item3.type;
		case 4: return m_item4.type;
		case 5: return m_item5.type;
		case 6: return m_item6.type;
		default: return m_item1.type;
		}
	}

	Item::Rarity getItemRarity(int index) const {

		switch (index) {

		case 1: return m_item1.rarity;
		case 2: return m_item2.rarity;
		case 3: return m_item3.rarity;
		case 4: return m_item4.rarity;
		case 5: return m_item5.rarity;
		case 6: return m_item6.rarity;
		default: return m_item1.rarity;
		}
	}

	Item::Attribute getItemAtttribute(int index) const {

		switch (index) {

		case 1: return m_item1.attribute;
		case 2: return m_item2.attribute;
		case 3: return m_item3.attribute;
		case 4: return m_item4.attribute;
		case 5: return m_item5.attribute;
		case 6: return m_item6.attribute;
		default: return m_item1.attribute;
		}
	}

	void setItem(int index, const Item& item) {

		switch (index) {

		case 1: m_item1 = item; break;
		case 2: m_item2 = item; break;
		case 3: m_item3 = item; break;
		case 4: m_item4 = item; break;
		case 5: m_item5 = item; break;
		case 6: m_item6 = item; break;
		}
	}

	bool getItemSoldState(int index) const {

		switch (index) {

		case 1: return m_item1.isSold; break;
		case 2: return m_item2.isSold; break;
		case 3: return m_item3.isSold; break;
		case 4: return m_item4.isSold; break;
		case 5: return m_item5.isSold; break;
		case 6: return m_item6.isSold; break;
		default: return m_item1.isSold; break;
		}
	}

	void setItemSoldState(int index, bool state) {

		switch (index) {

		case 1: m_item1.isSold = state; break;
		case 2: m_item2.isSold = state; break;
		case 3: m_item3.isSold = state; break;
		case 4: m_item4.isSold = state; break;
		case 5: m_item5.isSold = state; break;
		case 6: m_item6.isSold = state; break;
		}
	}

private:

	Item m_item1{};
	Item m_item2{};
	Item m_item3{};
	Item m_item4{};
	Item m_item5{};
	Item m_item6{};
};

void initiateShopPhase(ShopItems& items, Player& player);
void displayShop(ShopItems& items, Player& player);
int calculatePrice(Item::Type item, Item::Rarity rarity, Item::Attribute attribute, bool isSell);
const Item::Type& getRandomItem();
const Item::Rarity& getRandomRarity();
const Item::Attribute& getRandomAttribute();