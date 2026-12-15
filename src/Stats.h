#pragma once

// level, currentHealth, maxHealth, defense, damage, hitChance, critChance
struct Stats {

	int level{ 1 };
	int currentHealth{ 100 };
	int maxHealth{ 100 };
	int defense{ 0 };
	int damage{ 3 };
	int hitChance{ 70 };
	int critChance{ 20 };
};