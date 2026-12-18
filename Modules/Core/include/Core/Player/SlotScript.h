#pragma once
#include <UI/UI_Behaviour.h>
#include <UI/UI_Object.h>
#include <Core/Player/SlotType.h>

class SlotScript : public Engine::UI::UI_Behaviour<SlotScript> {
public:
	SlotScript() = default;
	~SlotScript() = default;

	void set_slot_obj(Engine::UI::UI_Obj_Ptr slot) { slot_obj = slot; }
	void set_slot_index(uint32_t index) { slot_index = index; }
	void set_slot_type(SlotType type) { slot_type = type; }

	void On_Pointer_Enter();
	void On_Pointer_Exit();

	void On_MLB_Down() const;
	void On_MRB_Down() const;
private:
	SlotType slot_type = SlotType::BaseSlot;
	uint16_t slot_index = 0;
	Engine::UI::UI_Obj_Ptr slot_obj;
};

class CraftSlotScript : public Engine::UI::UI_Behaviour<CraftSlotScript> {
public:
	CraftSlotScript() = default;
	~CraftSlotScript() = default;

	void set_slot_obj(Engine::UI::UI_Obj_Ptr slot) { slot_obj = slot; }
	void set_slot_index(uint32_t index) { slot_index = index; }
	void set_slot_type(SlotType type) { slot_type = type; }

	void On_Pointer_Enter();
	void On_Pointer_Exit();

	void On_MLB_Down() const;
	void On_MLB_Up() const;
private:
	SlotType slot_type = SlotType::CraftSlot;
	uint16_t slot_index = 0;
	Engine::UI::UI_Obj_Ptr slot_obj;
};