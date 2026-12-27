#pragma once
#include <Resources/ResourceData.h>
#include <Utility/DataParser.h>
#include <Utility/SimpleArray.h>

namespace Engine::Object {
	enum ObjectType : uint8_t {
		None, Block, MultiBlockTile, MultiBlock, Wall, Item, Weapon, Ammo, Consumable, Armor, Artifact, COUNT
	};

	class ObjectInfo {
	public:
		ObjectInfo(ObjectType type);
		virtual ~ObjectInfo() {}
		void _set_UID(std::string_view uid);
		bool _has_tag(const uint16_t& TAG) const;
		void _sort_tags() const;
		virtual void fill_data(const nlohmann::json& data);
		virtual void fill_dependent_data(const nlohmann::json& data);
	public:
		ObjectType objectType = ObjectType::None;
		std::string_view uid, name;
		Engine::Util::SimpleArray<uint16_t> tags;
		Engine::Util::SimpleArray<uint32_t> sprites;
		Engine::Util::SimpleArray<Engine::Resource::DropEntry> drops;
		Engine::Util::SimpleArray<Engine::Resource::EffectEntry> effects;
		Engine::Util::SimpleArray<uint16_t> lights;
	};
}