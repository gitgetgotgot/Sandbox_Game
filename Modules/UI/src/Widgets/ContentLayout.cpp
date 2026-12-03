#include "UI/Widgets/ContentLayout.h"
#include "UI/UI_ObjectManager.h"

void Engine::UI::ContentLayout::set_layout_type(LayoutType type) {
	this->layout_type = type;
}

void Engine::UI::ContentLayout::set_border_offsets(float offset_left, float offset_top) {
	border_x_offset = offset_left;
	border_y_offset = offset_top;
}

void Engine::UI::ContentLayout::set_content_children_offset(float children_offset) {
	content_children_offset = children_offset;
}

void Engine::UI::ContentLayout::update_content() {
	layout_is_updated = false;
	//amount of children is changed -> replace all children
	auto* content_obj = UI_ObjectManager::Instance().get(object_id);
	if (UI_Transform& tr = content_obj->transform; last_children_size != tr.children.size()) {
		last_children_size = tr.children.size();

		//get left and top corners of view
		const float left_corner = tr.local_pos.x - tr.size.x * tr.pivot.x;
		const float top_corner = tr.local_pos.y + tr.size.y * tr.pivot.y;

		// setup initial offsets with alignment at Top Left corner
		float current_x_offset = left_corner + border_x_offset;
		float current_y_offset = top_corner - border_y_offset;

		float max_element_x_size = 0.0f;
		float max_element_y_size = 0.0f;

		const bool is_horizontal = layout_type == LayoutType::LAYOUT_HORIZONTAL;
		const bool is_vertical = layout_type == LayoutType::LAYOUT_VERTICAL;

		for (auto& child_id : tr.children) {
			UI_Transform& child_tr = UI_ObjectManager::Instance().get(child_id)->transform;
			child_tr.set_local_pos(
				current_x_offset + child_tr.size.x * 0.5f,
				current_y_offset - child_tr.size.y * 0.5f
			);
			if (is_horizontal) current_x_offset += child_tr.size.x + content_children_offset;
			if (is_vertical)   current_y_offset -= child_tr.size.y + content_children_offset;

			max_element_x_size = child_tr.size.x > max_element_x_size ? child_tr.size.x : max_element_x_size;
			max_element_y_size = child_tr.size.y > max_element_y_size ? child_tr.size.y : max_element_y_size;
		}
		current_x_offset += border_x_offset;
		current_y_offset -= border_y_offset;

		// adjust offsets for axis
		if (!is_horizontal) current_x_offset += max_element_x_size;
		if (!is_vertical) current_y_offset -= max_element_y_size;

		// count total content width and height
		const float total_content_width = current_x_offset - left_corner; // x_offset will be positive and left_corner is negative
		const float total_content_height = top_corner - current_y_offset; // y_offset will be negative and top_corner is positive

		// max content X offset is negative and counts as difference between <view width> and <total content width>
		// max content Y offset is positive and counts as difference between <total content height> and <view width>
		current_max_content_offset.x = tr.size.x - total_content_width;
		current_max_content_offset.y = total_content_height - tr.size.y;

		// max content X offset can't be positive and max content Y offset can't be negative (happens if content size is less than view size)
		if (current_max_content_offset.x > 0.0f) current_max_content_offset.x = 0.0f;
		if (current_max_content_offset.y < 0.0f) current_max_content_offset.y = 0.0f;

		visible_part_value.x = tr.size.x / total_content_width;
		visible_part_value.y = tr.size.y / total_content_height;
		layout_is_updated = true;
	}
}

void Engine::UI::ContentLayout::force_update_content() {
	last_children_size = 0;
	update_content();
}

void Engine::UI::ContentLayout::mark_as_updated() {
	layout_is_updated = true;
}

void Engine::UI::ContentLayout::_set_normalized_offset_x(float value) {
	content_offset.x = value * current_max_content_offset.x;
}

void Engine::UI::ContentLayout::_set_normalized_offset_y(float value) {
	content_offset.y = value * current_max_content_offset.y;
}