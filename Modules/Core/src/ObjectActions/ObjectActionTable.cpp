#include <Core/ObjectActions/ObjectActionTable.h>
#include <Core/ObjectActions/DefaultActions.h>
#include <Objects/ObjectManager.h>

void Game::ObjectAction::ObjectActionTable::setup_base_actions() {
	default_types_actions.resize(Engine::Object::ObjectType::COUNT);

	auto& block_t = default_types_actions[Engine::Object::ObjectType::Block];
	block_t.lmb_press.fn = &Default::default_BLOCK_MLB_PRESS;
	block_t.world_rmb_press.fn = &Default::default_BLOCK_WORLD_MRB_PRESS;

	auto& multiblock_t = default_types_actions[Engine::Object::ObjectType::MultiBlock];
	multiblock_t.lmb_press.fn = &Default::default_MULTIBLOCK_MLB_PRESS;
	multiblock_t.world_rmb_press.fn = &Default::default_MULTIBLOCK_WORLD_MRB_PRESS;

	auto& wall_t = default_types_actions[Engine::Object::ObjectType::Wall];
	wall_t.lmb_press.fn = &Default::default_MULTIBLOCK_MLB_PRESS;

	auto& weapon_t = default_types_actions[Engine::Object::ObjectType::Weapon];
	weapon_t.lmb_press.fn = &Default::default_WEAPON_MLB_PRESS;
	weapon_t.lmb_hold.fn = &Default::default_WEAPON_MLB_HOLD;
	weapon_t.lmb_release.fn = &Default::default_WEAPON_MLB_RELEASE;
	weapon_t.rmb_press.fn = &Default::default_WEAPON_MRB_PRESS;

	auto& consumable_t = default_types_actions[Engine::Object::ObjectType::Consumable];
	consumable_t.lmb_press.fn = &Default::default_CONSUMABLE_MLB_PRESS;
}

bool Game::ObjectAction::ObjectActionTable::use_object_callback(uint16_t OBJECT_ID, ObjectActionType action_type) {
	auto* obj_info = Engine::Object::ObjectManager::Instance().get_object_info(OBJECT_ID);
	uint8_t type_ID = static_cast<uint8_t>(obj_info->objectType);

	ButtonAction* default_action = nullptr;
	ButtonAction* custom_action = nullptr;

	switch (action_type) {
		case ObjectActionType::LMB_PRESS:
			default_action = &default_types_actions[type_ID].lmb_press; break;
		case ObjectActionType::LMB_HOLD:
			default_action = &default_types_actions[type_ID].lmb_hold; break;
		case ObjectActionType::LMB_RELEASE:
			default_action = &default_types_actions[type_ID].lmb_release; break;
		case ObjectActionType::RMB_PRESS:
			default_action = &default_types_actions[type_ID].rmb_press; break;
		case ObjectActionType::WORLD_RMB_INTERACTION:
			default_action = &default_types_actions[type_ID].world_rmb_press; break;
	}

	if (auto* actions = specific_actions.get(OBJECT_ID); actions != nullptr) {
		switch (action_type) {
			case ObjectActionType::LMB_PRESS:
				custom_action = &actions->lmb_press; break;
			case ObjectActionType::LMB_HOLD:
				custom_action = &actions->lmb_hold; break;
			case ObjectActionType::LMB_RELEASE:
				custom_action = &actions->lmb_release; break;
			case ObjectActionType::RMB_PRESS:
				custom_action = &actions->rmb_press; break;
			case ObjectActionType::WORLD_RMB_INTERACTION:
				custom_action = &actions->world_rmb_press; break;
		}
	}

	if (custom_action && custom_action->fn) {
		bool ok = false;
		if (custom_action->mode == OverrideMode::Replace) {
			ok = custom_action->fn(OBJECT_ID);
		}
		else if (custom_action->mode == OverrideMode::Prepend) {
			ok = custom_action->fn(OBJECT_ID);
			if (default_action->fn && ok)
				ok = default_action->fn(OBJECT_ID);
		}
		else {// custom_action->mode == OverrideMode::Append
			if (default_action->fn)
				ok = default_action->fn(OBJECT_ID);
			if (ok) custom_action->fn(OBJECT_ID);
		}
		return ok;
	}
	else if (default_action->fn) {
		return default_action->fn(OBJECT_ID);
	}
	return false;
}