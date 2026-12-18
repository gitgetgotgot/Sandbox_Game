#pragma once
#include <cstdint>

namespace Engine::Core::Tags {
	inline uint16_t TAG_NONE;
//Objects
	//Block
	inline uint16_t TAG_SOLID_BLOCK;
	inline uint16_t TAG_WOOD;
	inline uint16_t TAG_TREE_TOP;
	inline uint16_t TAG_PLATFORM;
	inline uint16_t TAG_TORCH;
	inline uint16_t TAG_LIQUID;
	inline uint16_t TAG_GRASS;
	inline uint16_t TAG_PLANT;
	inline uint16_t TAG_GLASS;
	inline uint16_t TAG_BOTTLE;

	//MultiBlock
	inline uint16_t TAG_WORKBENCH;
	inline uint16_t TAG_FURNACE;
	inline uint16_t TAG_CHEST;
	inline uint16_t TAG_DOOR;
	inline uint16_t TAG_TABLE;
	inline uint16_t TAG_CHAIR;
	inline uint16_t TAG_ANVIL;
	inline uint16_t TAG_LAMP;
	inline uint16_t TAG_CHANDELIER;
	inline uint16_t TAG_LIFE_CRYSTAL;

	//Item
	inline uint16_t TAG_COIN;

	//Ammo
	inline uint16_t TAG_ARROW;
	inline uint16_t TAG_BULLET;

	//Weapon
	inline uint16_t TAG_PICKAXE;
	inline uint16_t TAG_SWORD;
	inline uint16_t TAG_PIERCING;
	inline uint16_t TAG_AXE;
	inline uint16_t TAG_HAMMER;
	inline uint16_t TAG_GUN;
	inline uint16_t TAG_SHOTGUN;
	inline uint16_t TAG_BOW;
	inline uint16_t TAG_THROWABLE;
	inline uint16_t TAG_SPEAR;
	inline uint16_t TAG_MAGICAL;

	//Consumable
	inline uint16_t TAG_POTION;
	inline uint16_t TAG_FOOD;

//Entities
	inline uint16_t TAG_SLIME;

	void register_core_tags();
}