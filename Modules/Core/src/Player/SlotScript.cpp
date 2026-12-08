#include "Core/Player/SlotScript.h"
#include "Core/Player/Inventory.h"

void SlotScript::set_slot_index(uint32_t index) {
	this->slot_index = index;
}

void SlotScript::set_slot_type(SlotType type) {
	this->slot_type = type;
}

void SlotScript::On_Pointer_Enter() {
	Inventory::Instance().show_tooltip(slot_index);
}

void SlotScript::On_Pointer_Exit() {
	Inventory::Instance().hide_tooltip();
}

void SlotScript::On_MLB_Down() {
	Inventory::Instance().on_slot_MLB_down(slot_index, slot_type);
}

void SlotScript::On_MLB_Held() {

}

void SlotScript::On_MRB_Down() {
	Inventory::Instance().on_slot_MRB_down(slot_index, slot_type);
}

void SlotScript::On_MRB_Held() {

}