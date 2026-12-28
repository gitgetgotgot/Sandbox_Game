#pragma once
#include <cstdint>
#include <glm/vec2.hpp>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/gtc/type_precision.hpp>

struct World_UB_Data {
	glm::mat4 viewMatrix{};
	glm::mat4 projectionMatrix{};
	glm::ivec2 world_size{};
	float global_light_value{};
	//double cycle_time{};
	float padding;
};

struct Vertex2f {
	Vertex2f() {}
	Vertex2f(float pX, float pY, float UVx, float UVy, uint32_t tex_array_id, uint32_t tex_id) {
		pos.x = pX; pos.y = pY;
		UV.x = UVx; UV.y = UVy;
		this->tex_array_id = tex_array_id;
		this->tex_id = tex_id;
	}
	glm::vec2 pos{ 0.0f };
	glm::vec2 UV{ 0.0f };
	uint32_t tex_array_id = 0;
	uint32_t tex_id = 0;
};

struct WorldSlot {
	uint16_t tile_id = 0;
	uint16_t wall_id = 0;
	uint16_t flags = 0;
};

struct ShaderLightingInfo {
	ShaderLightingInfo() {}
	ShaderLightingInfo(uint8_t r, uint8_t g, uint8_t b, uint8_t global_value, uint8_t source_value) {
		color.x = r; color.y = g; color.z = b;
		global_light_value = global_value;
		source_light_value = source_value;
	}
	glm::u8vec3 color{};
	uint8_t global_light_value{};
	uint8_t source_light_value{};
};