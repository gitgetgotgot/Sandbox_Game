#include "Resources/CoreTags.h"
#include "Resources/TagRegistry.h"

void Engine::Core::Tags::register_core_tags() {
	TAG_NONE =			Engine::Resource::TagRegistry::Instance().add_tag("Core:None");
	//Block
	TAG_SOLID_BLOCK =	Engine::Resource::TagRegistry::Instance().add_tag("Core:SolidBlock");
	TAG_WOOD =			Engine::Resource::TagRegistry::Instance().add_tag("Core:Wood");
	TAG_TREE_TOP =		Engine::Resource::TagRegistry::Instance().add_tag("Core:TreeTop");
	TAG_PLATFORM =		Engine::Resource::TagRegistry::Instance().add_tag("Core:Platform");
	TAG_TORCH =			Engine::Resource::TagRegistry::Instance().add_tag("Core:Torch");
	TAG_LIQUID =		Engine::Resource::TagRegistry::Instance().add_tag("Core:Liquid"); //should probably make new Object for liquids later
	TAG_GRASS =			Engine::Resource::TagRegistry::Instance().add_tag("Core:Grass");
	TAG_PLANT =			Engine::Resource::TagRegistry::Instance().add_tag("Core:Plant");
	TAG_GLASS =			Engine::Resource::TagRegistry::Instance().add_tag("Core:Glass");
	TAG_BOTTLE =		Engine::Resource::TagRegistry::Instance().add_tag("Core:Bottle");

	//Multiblock
	TAG_WORKBENCH =		Engine::Resource::TagRegistry::Instance().add_tag("Core:Workbench");
	TAG_FURNACE =		Engine::Resource::TagRegistry::Instance().add_tag("Core:Furnace");
	TAG_CHEST =			Engine::Resource::TagRegistry::Instance().add_tag("Core:Chest");
	TAG_DOOR =			Engine::Resource::TagRegistry::Instance().add_tag("Core:Door");
	TAG_TABLE =			Engine::Resource::TagRegistry::Instance().add_tag("Core:Table");
	TAG_CHAIR =			Engine::Resource::TagRegistry::Instance().add_tag("Core:Chair");
	TAG_ANVIL =			Engine::Resource::TagRegistry::Instance().add_tag("Core:Anvil");
	TAG_LAMP =			Engine::Resource::TagRegistry::Instance().add_tag("Core:Lamp");
	TAG_CHANDELIER =	Engine::Resource::TagRegistry::Instance().add_tag("Core:Chandelier");
	TAG_LIFE_CRYSTAL =	Engine::Resource::TagRegistry::Instance().add_tag("Core:LyfeCrystal");

	//Item
	TAG_COIN =			Engine::Resource::TagRegistry::Instance().add_tag("Core:Coin");

	//Ammo
	TAG_ARROW =			Engine::Resource::TagRegistry::Instance().add_tag("Core:Arrow");
	TAG_BULLET =		Engine::Resource::TagRegistry::Instance().add_tag("Core:Bullet");

	//Weapon
	TAG_PICKAXE =		Engine::Resource::TagRegistry::Instance().add_tag("Core:Pickaxe");
	TAG_SWORD =			Engine::Resource::TagRegistry::Instance().add_tag("Core:Sword");
	TAG_PIERCING =		Engine::Resource::TagRegistry::Instance().add_tag("Core:Piercing");
	TAG_AXE =			Engine::Resource::TagRegistry::Instance().add_tag("Core:Axe");
	TAG_HAMMER =		Engine::Resource::TagRegistry::Instance().add_tag("Core:Hammer");
	TAG_GUN =			Engine::Resource::TagRegistry::Instance().add_tag("Core:Gun");
	TAG_SHOTGUN =		Engine::Resource::TagRegistry::Instance().add_tag("Core:Shotgun");
	TAG_BOW =			Engine::Resource::TagRegistry::Instance().add_tag("Core:Bow");
	TAG_THROWABLE =		Engine::Resource::TagRegistry::Instance().add_tag("Core:Throwable");
	TAG_SPEAR =			Engine::Resource::TagRegistry::Instance().add_tag("Core:Spear");
	TAG_MAGICAL =		Engine::Resource::TagRegistry::Instance().add_tag("Core:Magical");

	//Consumable
	TAG_POTION =		Engine::Resource::TagRegistry::Instance().add_tag("Core:Potion");
	TAG_FOOD =			Engine::Resource::TagRegistry::Instance().add_tag("Core:Food");

	//Enemies
	TAG_SLIME =			Engine::Resource::TagRegistry::Instance().add_tag("Core:Slime");
}