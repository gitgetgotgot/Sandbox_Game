#pragma once
#include <cstdint>

namespace Game::ObjectAction::Default {
	bool default_BLOCK_MLB_PRESS(uint16_t OBJECT_ID);
	bool default_BLOCK_WORLD_MRB_PRESS(uint16_t OBJECT_ID);
	
	bool default_MULTIBLOCK_MLB_PRESS(uint16_t OBJECT_ID);
	bool default_MULTIBLOCK_WORLD_MRB_PRESS(uint16_t OBJECT_ID);
	
	bool default_WALL_MLB_PRESS(uint16_t OBJECT_ID);
	
	bool default_WEAPON_MLB_PRESS(uint16_t OBJECT_ID);
	bool default_WEAPON_MLB_HOLD(uint16_t OBJECT_ID);
	bool default_WEAPON_MLB_RELEASE(uint16_t OBJECT_ID);
	bool default_WEAPON_MRB_PRESS(uint16_t OBJECT_ID);
	
	bool default_CONSUMABLE_MLB_PRESS(uint16_t OBJECT_ID);
}