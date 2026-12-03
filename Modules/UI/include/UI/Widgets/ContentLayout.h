#pragma once
#include "UI/UI_Comp_Ptr.h"

namespace Engine::UI {
	class ContentLayout : public UI_Component<ContentLayout> {
		friend class UI_BehaviourSystem;
		friend class ScrollView;
		friend class Canvas;
		enum LayoutType : uint8_t { LAYOUT_VERTICAL, LAYOUT_HORIZONTAL, LAYOUT_GRID };
	public:
		ContentLayout() = default;
		ContentLayout(uint32_t object_id) :
			UI_Component(object_id, UI_Component_Type::UI_SCROLL_VIEW_CONTENT, UI_Render_Type::UI_NONE) {
		}
		~ContentLayout() = default;

		void set_layout_type(LayoutType type);
		void set_border_offsets(float offset_left, float offset_top);
		void set_content_children_offset(float children_offset);
		void update_content();
		void force_update_content();
		void mark_as_updated();
	private:
		void _set_normalized_offset_x(float value);
		void _set_normalized_offset_y(float value);
	private:
		LayoutType layout_type = LayoutType::LAYOUT_VERTICAL;
		bool layout_is_updated = false; // flag that is used for ScrollView
		uint16_t last_children_size = 0;

		glm::vec2 content_offset{ 0.0f };
		glm::vec2 current_max_content_offset{ 0.0f };
		glm::vec2 visible_part_value{ 0.0f }; // [0.0, 1.0f]

		float border_x_offset = 0.01f;
		float border_y_offset = 0.01f;
		float content_children_offset = 0.01f;
	};
}