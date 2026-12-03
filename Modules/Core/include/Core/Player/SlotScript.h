#pragma once
#include <UI/UI_Behaviour.h>
#include <UI/Widgets/Image.h>
#include <UI/UI_Object.h>
#include <Core/Player/SlotType.h>

class SlotScript : public Engine::UI::UI_Behaviour<SlotScript> {
public:
	SlotScript() = default;
	~SlotScript() = default;

	void set_slot_index(uint32_t index);
	void set_slot_type(SlotType type);

	void On_Pointer_Enter();
	void On_Pointer_Exit();

	void On_MLB_Down();
	void On_MLB_Held();

	void On_MRB_Down();
	void On_MRB_Held();
private:
	SlotType slot_type = SlotType::BaseSlot;
	uint16_t slot_index = 0;
};