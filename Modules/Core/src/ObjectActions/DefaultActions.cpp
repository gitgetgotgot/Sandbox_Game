#include <Core/ObjectActions/DefaultActions.h>
#include "Core/World/WorldManager.h"
#include <DeviceSystem/DeviceContext.h>
#include <Objects/ObjectManager.h>
#include <Objects/ObjectTypes/WeaponInfo.h>
#include <Resources/CoreTags.h>

#include <print>

bool Game::ObjectAction::Default::default_BLOCK_MLB_PRESS(uint16_t OBJECT_ID) {
	auto* world = WorldManager::Instance().get_active_world();
	return world->place_tile(DeviceContext::mouse.world_x_pos, DeviceContext::mouse.world_y_pos, OBJECT_ID);
}
bool Game::ObjectAction::Default::default_BLOCK_WORLD_MRB_PRESS(uint16_t OBJECT_ID) {

	return false;
}

bool Game::ObjectAction::Default::default_MULTIBLOCK_MLB_PRESS(uint16_t OBJECT_ID) {
	auto* world = WorldManager::Instance().get_active_world();
	return world->place_tile(DeviceContext::mouse.world_x_pos, DeviceContext::mouse.world_y_pos, OBJECT_ID);
}
bool Game::ObjectAction::Default::default_MULTIBLOCK_WORLD_MRB_PRESS(uint16_t OBJECT_ID) {
	const auto* obj_info = Engine::Object::ObjectManager::Instance().get_object_info(OBJECT_ID);

	if (obj_info->_has_tag(Engine::Core::Tags::TAG_CHEST)) {
		std::print("Interacted with CHEST\n");
		//main_player_ptr->inventory.open_chest(static_cast<Engine::Object::ChestComponent*>(object_components[slot_index].get())->chest_slots);
		return true;
	}
	else if (obj_info->_has_tag(Engine::Core::Tags::TAG_DOOR)) {
		std::print("Interacted with DOOR\n");
		return true;
	}
	return false;
}


bool Game::ObjectAction::Default::default_WALL_MLB_PRESS(uint16_t OBJECT_ID) {
	auto* world = WorldManager::Instance().get_active_world();
	return world->place_wall(DeviceContext::mouse.world_x_pos, DeviceContext::mouse.world_y_pos, OBJECT_ID);
}


bool Game::ObjectAction::Default::default_WEAPON_MLB_PRESS(uint16_t OBJECT_ID) {
	auto* world = WorldManager::Instance().get_active_world();
	const auto* obj_info = Engine::Object::ObjectManager::Instance().get_object_info(OBJECT_ID);
	const auto* weapon_info = static_cast<const Engine::Object::WeaponInfo*>(obj_info);

	bool use_swing = false; 

	if (weapon_info->_has_tag(Engine::Core::Tags::TAG_PICKAXE)) {
		world->destroy_tile(DeviceContext::mouse.world_x_pos, DeviceContext::mouse.world_y_pos);
	}
	if (weapon_info->_has_tag(Engine::Core::Tags::TAG_AXE)) {

	}
	if (weapon_info->_has_tag(Engine::Core::Tags::TAG_HAMMER)) {
		world->destroy_wall(DeviceContext::mouse.world_x_pos, DeviceContext::mouse.world_y_pos);
	}

	return true;
}
bool Game::ObjectAction::Default::default_WEAPON_MLB_HOLD(uint16_t OBJECT_ID) {

	return true;
}
bool Game::ObjectAction::Default::default_WEAPON_MLB_RELEASE(uint16_t OBJECT_ID) {

	return true;
}
bool Game::ObjectAction::Default::default_WEAPON_MRB_PRESS(uint16_t OBJECT_ID) {
	
	return true;
}


bool Game::ObjectAction::Default::default_CONSUMABLE_MLB_PRESS(uint16_t OBJECT_ID) {
	// consume item somehow...
	return true;
}