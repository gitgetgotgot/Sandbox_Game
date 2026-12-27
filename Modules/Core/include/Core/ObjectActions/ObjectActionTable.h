#pragma once
#include <cstdint>
#include <vector>
#include <Utility/SparseSet.h>

namespace Game::ObjectAction {
	enum class OverrideMode : uint8_t {
		Replace, // skip default handler, run only this handler
		Prepend, // run this, then default
		Append   // run default, then run this
	};

	using ActionFn = bool (*)(uint16_t OBJECT_ID);

	struct ButtonAction {
		ActionFn fn = nullptr;
		OverrideMode mode = OverrideMode::Replace;
	};

	struct ObjectActions {
		ButtonAction lmb_press;
		ButtonAction lmb_hold;
		ButtonAction lmb_release;
		ButtonAction rmb_press;
		ButtonAction world_rmb_press;
	};

	enum class ObjectActionType : uint8_t {
		LMB_PRESS, LMB_HOLD, LMB_RELEASE, RMB_PRESS, WORLD_RMB_INTERACTION
	};

	class ObjectActionTable {
	public:
		static ObjectActionTable& Instance() {
			static ObjectActionTable t;
			return t;
		}
		void setup_base_actions();
		bool use_object_callback(uint16_t OBJECT_ID, ObjectActionType action_type);
		//bool try_world_MRB_press_interaction(uint16_t OBJECT_ID);
	private:
		std::vector<ObjectActions> default_types_actions;
		Engine::Util::sparse_set<ObjectActions> specific_actions;
	};
}