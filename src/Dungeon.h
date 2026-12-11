#pragma once

#include "Player.h"
#include "Stats.h"

class Monster {

public:

	enum Type {

		slime,
		goblin,
		skeleton,
		orc,
		ogre,
		cyclops,
		dragon,
	};

	enum class StatusEffect {

		ns,
		ignited,
		frozen,
	};

	constexpr Monster() = default;

	constexpr explicit Monster(Type type, Stats stats, StatusEffect status);

	constexpr Type type() const { return m_type; }
	constexpr int currentHealth() const   { return m_stats.currentHealth; }
	constexpr int maxHealth() const	    { return m_stats.maxHealth; }
	constexpr int defense() const		    { return m_stats.defense; }
	constexpr int level() const		    { return m_stats.level; }
	constexpr StatusEffect status() const { return m_status; }

	constexpr void setCurrentHealth(int currentHealth) { m_stats.currentHealth = currentHealth; }
	constexpr void setMaxHealth(int maxHealth)		 { m_stats.maxHealth = maxHealth; }
	constexpr void setDefense(int defense)			 { m_stats.defense = defense; }
	constexpr void setLevel(int level)				 { m_stats.level = level; }
	constexpr void setStatus(StatusEffect status)		 { m_status = status; }

	bool isHit() const;
	bool isCrit() const;
	int calculateDamage(Player& player) const;
	void attack(Player& player) const;

private:

	Type m_type{ slime };
	Stats m_stats{ 1, 200, 200, 0, 2, 60, 10 };
	StatusEffect m_status{ StatusEffect::ns };
};

class Dungeon {

public:

	explicit Dungeon(Monster currentMonster, int floor, int numberOfMonsters);

	constexpr Monster& currentMonster() { return m_currentMonster; }
	constexpr const Monster& currentMonster() const { return m_currentMonster; }
	constexpr int floor() const { return m_floor; }
	constexpr int numberOfMonsters() const { return m_numberOfMonsters; }

	constexpr void setCurrentMonster(Monster currentMonster) { m_currentMonster = currentMonster; }
	constexpr void setFloor(int floor) { m_floor = floor; }
	constexpr void setNumberOfMonsters(int numberOfMonsters) { m_numberOfMonsters = numberOfMonsters; }

private:

	Monster m_currentMonster{ Monster::slime, Stats{ 1, 20, 20, 0, 2, 60, 10 }, Monster::StatusEffect::ns };
	int m_floor{ 1} ;
	int m_numberOfMonsters{ 2 };
};

bool startDungeon(Dungeon& dungeon, Player& player);
constexpr int getHealthBarValue(int currentHealth, int maxHealth);

enum class ActionResult {

	na,
	survived,
	died,
	cancelled,
};