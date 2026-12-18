#pragma once
#include <cstdint>

enum class SlotType : uint8_t {
	BaseSlot, ChestSlot, CurrencySlot, AmmoSlot,
	CraftSlot, CraftInfoSlot, AvailableCraftSlot
};