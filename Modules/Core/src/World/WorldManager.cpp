#include "Core/World/WorldManager.h"
#include "Core/MainMenuUI/SavesPage.h"
#include <Objects/ObjectManager.h>
#include <fstream>
#include <iostream>
#include <Core/Player/Inventory.h>
#include <Core/GameUI/GameUIController.h>

void WorldManager::create_world(const std::string& name, const World::WorldOptions& options) {
	world_created = false;
	worker_thread.reset();
	worker_thread = std::make_unique<std::jthread>(&WorldManager::_world_generator, this, name, options);
}

void WorldManager::load_world(const std::filesystem::path& save_file_path) {
	world_loaded = false;

	std::string world_name = save_file_path.filename().string();
	worlds[world_name] = std::make_unique<World>();
	worlds[world_name]->init_render_buffers();

	worker_thread.reset();
	worker_thread = std::make_unique<std::jthread>(&WorldManager::_world_loader, this, save_file_path);
}

void WorldManager::save_world() {
	world_saved = false;
	worker_thread.reset();
	worker_thread = std::make_unique<std::jthread>(&WorldManager::_world_saver, this);
}

void WorldManager::free_world_data() {
	// worlds data contains GPU buffers and is fully deleted only in main thread after saving because of OpenGL context
	worlds.erase(active_world_name);
}

void WorldManager::switch_active_world(const std::string& name) {
	active_world = worlds[name].get();
	active_world_name = name;
}

void WorldManager::update_active_world_buffers() {
	if (active_world) active_world->init_chunk_buffers();
}

void WorldManager::update() {
	if (active_world) active_world->update();
}

void WorldManager::render(Engine::Graphics::Renderer* renderer) {
	if (active_world) active_world->render(renderer);
}

void WorldManager::clear() {
	for (auto& [name, world] : worlds) {
		if (world) world.reset();
	}
}


bool WorldManager::world_is_created() {
	return world_created;
}

bool WorldManager::world_is_saved() {
	return world_saved;
}

bool WorldManager::world_is_loaded() {
	return world_loaded;
}


void WorldManager::_world_generator(const std::string& name, const World::WorldOptions& options) {
	// set world options
	// world has 64x64 chunks and its size can be divided by 64 without leftovers
	uint16_t width = 4224, height = 1216;
	if (options.size == World::WorldOptions::WorldSize::SMALL) {
		width = 4224; height = 1216;
	}
	else if (options.size == World::WorldOptions::WorldSize::MEDIUM) {
		width = 6336; height = 1856;
	}
	else if (options.size == World::WorldOptions::WorldSize::LARGE) {
		width = 8448; height = 2432;
	}
	else if(options.size == World::WorldOptions::WorldSize::LARGE_PLUS_PLUS) {
		width = 12672; height = 3648;
	}

	WorldSlot* world_slots = new WorldSlot[width * height];
	std::unordered_map<uint32_t, std::unique_ptr<Engine::Object::ObjectComponent>> components;

	_build_world_data(width, height, world_slots, components);

	_save_world_data(name, width, height, world_slots, components);

	delete[] world_slots;
	//std::this_thread::sleep_for(std::chrono::seconds(1));
	world_created = true;
}

void WorldManager::_world_loader(const std::filesystem::path& save_file_path) {
	std::string world_name = save_file_path.filename().string();
	World* world = worlds[world_name].get();

	std::filesystem::path file_path;
	// meta file
	{
		file_path = save_file_path / "meta.save";
		std::ifstream in(file_path, std::ios::binary);
		if (!in.is_open()) return;
		in.read(reinterpret_cast<char*>(&world->width), sizeof(uint16_t));
		in.read(reinterpret_cast<char*>(&world->height), sizeof(uint16_t));
		if (!in || world->width == 0 || world->height == 0) return;
		world->init_tiles_buffer();
	}
	// tiles file
	{
		file_path = save_file_path / "tiles.save";
		std::ifstream in(file_path, std::ios::binary);
		if (!in.is_open()) return;

		// 1. make up-to-date ID table
		std::vector<uint16_t> table;

		uint32_t table_size;
		in.read(reinterpret_cast<char*>(&table_size), sizeof(uint32_t));
		if (!in) return;
		table.resize(table_size);

		for (uint32_t i = 0; i < table_size; ++i) {
			// UID will never be more than 256 characters
			uint8_t UID_size;
			in.read(reinterpret_cast<char*>(&UID_size), sizeof(uint8_t));
			std::string UID;
			UID.resize(UID_size);
			in.read(UID.data(), UID_size);
			if (!in) return;
			auto correct_ID = Engine::Object::ObjectManager::Instance().get_object_id(UID);
			if (correct_ID.has_value()) {
				table[i] = correct_ID.value();
			}
			else {
				table[i] = 0; // just place "Core:Air" for now
			}
		}

		// 2. read tiles
		for (uint16_t x = 0; x < world->width; ++x) {
			for (uint16_t y = 0; y < world->height; ++y) {
				WorldSlot slot;
				in.read(reinterpret_cast<char*>(&slot), sizeof(WorldSlot));
				if (!in) return;
				if (slot.tile_id >= table.size() || slot.wall_id >= table.size()) return;
				slot.tile_id = table[slot.tile_id];
				slot.wall_id = table[slot.wall_id];
				world->world_slots[y * world->width + x] = slot;
			}
		}
	}
	switch_active_world(world_name);
	//std::this_thread::sleep_for(std::chrono::seconds(1));

	// load Game UI --> init Inventory --> etc.
	GameUIController::Instance().init();
	Inventory::Instance().init();

	world_loaded = true;
}

void WorldManager::_world_saver() {
	// 1) save world data
	_save_world_data(
		active_world_name, active_world->width, active_world->height,
		active_world->world_slots, active_world->object_components
	);

	// 2) delete world tiles data
	active_world->uninit_tiles_buffer();

	//std::this_thread::sleep_for(std::chrono::seconds(1));
	world_saved = true;
}

void WorldManager::_build_world_data(
	uint16_t world_width, uint16_t world_height,
	WorldSlot* world_slots,
	std::unordered_map<uint32_t, std::unique_ptr<Engine::Object::ObjectComponent>>& components
) {
	uint16_t stone_tile_id = Engine::Object::ObjectManager::Instance().get_object_id("Core:Stone").value();
	uint16_t dirt_tile_id = Engine::Object::ObjectManager::Instance().get_object_id("Core:Dirt").value();
	uint16_t grass_dirt_tile_id = Engine::Object::ObjectManager::Instance().get_object_id("Core:Grass Dirt").value();

	uint16_t ground_height = uint16_t(float(world_height) * 0.75f); //world ground is 75% of world height
	uint16_t dirt_layer_height = 5;

	//fill stone layer
	uint16_t stone_layer_endpoint = ground_height - 1 - dirt_layer_height;
	for (uint16_t x = 0; x < world_width; ++x) {
		for (uint16_t y = 0; y < stone_layer_endpoint; ++y) {
			world_slots[y * world_width + x].tile_id = stone_tile_id;
		}
	}
	//fill dirt layer
	uint16_t dirt_layer_endpoint = ground_height - 1;
	for (uint16_t x = 0; x < world_width; ++x) {
		for (uint16_t y = ground_height - 1 - dirt_layer_height; y < dirt_layer_endpoint; ++y) {
			world_slots[y * world_width + x].tile_id = dirt_tile_id;
		}
	}
	//fill grass dirt layer
	uint16_t grass_dirt_layer = ground_height - 1;
	for (uint16_t x = 0; x < world_width; ++x) {
		for (uint16_t y = ground_height - 1; y < ground_height; ++y) {
			world_slots[grass_dirt_layer * world_width + x].tile_id = grass_dirt_tile_id;
		}
	}
}

void WorldManager::_save_world_data(
	const std::string& name,
	const uint16_t world_width, const uint16_t world_height,
	const WorldSlot* world_slots,
	const std::unordered_map<uint32_t, std::unique_ptr<Engine::Object::ObjectComponent>>& components
) {
	std::filesystem::path root = "Saves";
	std::filesystem::path save_path = root / name;
	std::error_code ec;
	// all necessary folders will be created if they dont't exist (if no error occurs)
	std::filesystem::create_directories(save_path, ec);
	if (ec) {
		std::cerr << "Error occured while trying to save world <" << name << ">: " << ec.message() << std::endl;
		return;
	}

	std::filesystem::path file_path;
	// meta file
	{
		file_path = save_path / "meta.save";
		std::ofstream out(file_path, std::ios::binary);
		//write world size
		out.write(reinterpret_cast<const char*>(&world_width), sizeof(uint16_t));
		out.write(reinterpret_cast<const char*>(&world_height), sizeof(uint16_t));
	}
	// tiles file
	{
		file_path = save_path / "tiles.save";
		std::ofstream out(file_path, std::ios::binary);

		// 1. write ID_to_UID table
		std::vector<std::string_view> ID_to_UID_table;
		Engine::Object::ObjectManager::Instance().build_ID_to_UID_table(ID_to_UID_table);

		uint32_t table_size = ID_to_UID_table.size();
		out.write(reinterpret_cast<const char*>(&table_size), sizeof(uint32_t));

		for (uint32_t i = 0; i < table_size; ++i) {
			const std::string_view& UID = ID_to_UID_table[i];
			// UID will never be more than 256 characters
			const uint8_t UID_size = static_cast<uint8_t>(UID.size());
			out.write(reinterpret_cast<const char*>(&UID_size), sizeof(uint8_t));
			out.write(UID.data(), UID_size);
		}

		// 2. write tiles
		for (uint16_t x = 0; x < world_width; ++x) {
			for (uint16_t y = 0; y < world_height; ++y) {
				out.write(reinterpret_cast<const char*>(&world_slots[y * world_width + x]), sizeof(WorldSlot));
			}
		}
	}
	// components file
	{
		file_path = save_path / "components.save";
		std::ofstream out(file_path, std::ios::binary);
		
	}
	// entities file
	{
		file_path = save_path / "entities.save";
		std::ofstream out(file_path, std::ios::binary);
		// write entities data
	}
}