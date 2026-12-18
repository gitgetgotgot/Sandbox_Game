#include "Core/Player/SlotScript.h"
#include "Core/Player/Inventory.h"

void SlotScript::On_Pointer_Enter() {
	Inventory::Instance().show_tooltip(slot_obj, slot_type, slot_index);
}

void SlotScript::On_Pointer_Exit() {
	Inventory::Instance().hide_tooltip();
}

void SlotScript::On_MLB_Down() const {
	Inventory::Instance().on_slot_MLB_down(slot_index, slot_type);
}

void SlotScript::On_MRB_Down() const {
	Inventory::Instance().on_slot_MRB_down(slot_index, slot_type);
}


void CraftSlotScript::On_Pointer_Enter() {
	Inventory::Instance().show_tooltip(slot_obj, slot_type, slot_index);
}

void CraftSlotScript::On_Pointer_Exit() {
	Inventory::Instance().hide_tooltip();
	if (slot_type == SlotType::CraftSlot)
		Inventory::Instance().cancel_hold_craft();
}

void CraftSlotScript::On_MLB_Down() const {
	Inventory::Instance().on_craft_slot_MLB_down(slot_index, slot_type);
}

void CraftSlotScript::On_MLB_Up() const {
	if (slot_type == SlotType::CraftSlot)
		Inventory::Instance().cancel_hold_craft();
}