#pragma once
#include "UI/UI_Object.h"
#include "UI/Canvas.h"
#include "UI/Widgets/SDF_Text.h"
#include <string>

namespace Engine::UI {
	class UI_Creator {
	public:
		static UI_Canvas_Ptr create_canvas();

		static UI_Obj_Ptr create_ui_empty_object();

		static UI_Obj_Ptr create_image();
		static UI_Obj_Ptr create_image(
			uint32_t sprite_id, glm::vec2 size, glm::vec2 local_pos, const glm::vec4& color = glm::vec4(1.0f)
		);

		static UI_Obj_Ptr create_image9sliced();
		static UI_Obj_Ptr create_image9sliced(
			uint32_t sprite9sliced_id, glm::vec2 size, glm::vec2 local_pos, const glm::vec4& color = glm::vec4(1.0f), float border_size = 0.03f
		);

		static UI_Obj_Ptr create_tiled_image();
		static UI_Obj_Ptr create_tiled_image(
			uint32_t sprite_id, glm::vec2 size, glm::vec2 local_pos, glm::vec2 tiles_count, const glm::vec4& color = glm::vec4(1.0f)
		);

		static UI_Obj_Ptr create_SDF_text();
		static UI_Obj_Ptr create_SDF_text(
			glm::vec2 size, glm::vec2 local_pos, const std::string& text, float text_height,
			const glm::vec4& text_color = glm::vec4(1.0f), SDF_Text::TextAlign alignment = SDF_Text::TextAlign::MiddleLeft
		);

		static UI_Obj_Ptr create_panel();
		static UI_Obj_Ptr create_panel(glm::vec2 size, glm::vec2 local_pos, uint32_t sprite_id, const glm::vec4& color);

		static UI_Obj_Ptr create_button();
		static UI_Obj_Ptr create_button_image(
			glm::vec2 size, glm::vec2 local_pos, bool image_is_9_sliced, uint32_t sprite_id, bool has_text = false,
			const std::string& txt = "Button", const glm::vec4& text_color = glm::vec4(1.0f), float text_height = 0.05f
		);

		static UI_Obj_Ptr create_input_field();
		// border size is for proper inner area size for text
		static UI_Obj_Ptr create_input_field_image(
			glm::vec2 size, glm::vec2 local_pos, bool image_is_9_sliced, uint32_t back_sprite_id,
			const glm::vec4& text_color, float text_height, float border_size, float sliced_img_border_size = 0.03f
		);

		static UI_Obj_Ptr create_scroll_view();
		static UI_Obj_Ptr create_scroll_view(glm::vec2 size, glm::vec2 local_pos);

		static UI_Obj_Ptr create_content_layout();
		static UI_Obj_Ptr create_content_layout(glm::vec2 size, glm::vec2 local_pos);

		static UI_Obj_Ptr create_scroll_bar();
		// slider_mode = false -> pageable_mode, vertical = false -> horizontal
		static UI_Obj_Ptr create_scroll_bar(
			glm::vec2 scroll_area_size, glm::vec2 track_size, glm::vec2 thumb_size, glm::vec2 local_pos,
			bool track_9_sliced, bool thumb_9_sliced, uint32_t track_sprite_id, uint32_t thumb_sprite_id,
			const glm::vec4& track_color, const glm::vec4& thumb_color,
			bool vertical, bool slider_mode, bool is_discrete = false, uint16_t discrete_steps = 0
		);
	private:
		UI_Creator() = default;
		~UI_Creator() = default;
	};
}