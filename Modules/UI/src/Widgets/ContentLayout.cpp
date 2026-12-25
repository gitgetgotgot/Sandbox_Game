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

void Engine::UI::ContentLayout::set_grid_size(uint32_t rows, uint32_t columns) {
	this->columns = columns;
	this->rows = rows;
}

void Engine::UI::ContentLayout::set_auto_scroll_on_update(AutoScroll auto_scroll) {
	this->auto_scroll = auto_scroll;
}

void Engine::UI::ContentLayout::set_content_active_count(uint32_t count) {
	content_is_updated = true;
	const uint32_t active_size = count > current_content_size ? current_content_size : count;
	uint32_t i = 0;
	UI_Transform& tr = UI_ObjectManager::Instance().get(object_id)->transform;

	if (count == 0) {
		for (uint32_t i = 0; i < current_content_size; ++i) {
			UI_ObjectManager::Instance().get(tr.children[i])->is_enabled = false;
		}
		current_max_content_offset = { 0.0f, 0.0f };
		visible_part_value = { 1.0f, 1.0f };
	}

	// enable all that are active
	for (; i < active_size; ++i) {
		UI_ObjectManager::Instance().get(tr.children[i])->is_enabled = true;
	}

	// disable all after active
	for (; i < current_content_size; ++i) {
		UI_ObjectManager::Instance().get(tr.children[i])->is_enabled = false;
	}

	UI_Transform& item_tr = UI_ObjectManager::Instance().get(tr.children[0])->transform;
	const float offset_x = item_tr.size.x + content_children_offset;
	const float offset_y = item_tr.size.y + content_children_offset;
	float total_content_width = 0.0f, total_content_height = 0.0f;
	if (active_size < columns)
		total_content_width = border_x_offset + active_size * offset_x;
	else
		total_content_width = border_x_offset + static_cast<float>(columns) * offset_x;
	total_content_height = border_y_offset + static_cast<float>(1 + active_size / rows) * offset_y;

	current_max_content_offset.x = tr.size.x - total_content_width;
	current_max_content_offset.y = total_content_height - tr.size.y;
	if (current_max_content_offset.x > 0.0f) current_max_content_offset.x = 0.0f;
	if (current_max_content_offset.y < 0.0f) current_max_content_offset.y = 0.0f;
	if (content_offset.x < current_max_content_offset.x) content_offset.x = current_max_content_offset.x;
	if (content_offset.y > current_max_content_offset.y) content_offset.y = current_max_content_offset.y;
	visible_part_value.x = tr.size.x / total_content_width;
	visible_part_value.y = tr.size.y / total_content_height;

	if (auto_scroll != 0) {
		apply_auto_scroll();
	}
}

void Engine::UI::ContentLayout::update_content() {
	content_is_updated = false;
	//amount of children is changed -> replace all children
	auto* content_obj = UI_ObjectManager::Instance().get(object_id);
	if (UI_Transform& tr = content_obj->transform; current_content_size != tr.children.size() || force_update) {
		content_is_updated = true;
		force_update = false;
		current_content_size = tr.children.size();

		uint16_t max_active_size = current_content_size;
		if (layout_type == LayoutType::LAYOUT_UNIFORM_GRID) {
			const uint32_t max_items = columns * rows;
			max_active_size = max_active_size < max_items ? max_active_size : max_items;
		}
		if (max_active_size == 0) {
			current_max_content_offset = { 0.0f, 0.0f };
			visible_part_value = { 1.0f, 1.0f };
			return;
		}

		//get left and top corners of view
		const float left_corner = tr.local_pos.x - tr.size.x * tr.pivot.x;
		const float top_corner = tr.local_pos.y + tr.size.y * tr.pivot.y;

		// setup initial offsets with alignment at Top Left corner
		float current_x_offset = left_corner + border_x_offset;
		float current_y_offset = top_corner - border_y_offset;

		if (layout_type == LayoutType::LAYOUT_UNIFORM_GRID) {
			UI_Transform& item_tr = UI_ObjectManager::Instance().get(tr.children[0])->transform;
			const float item_width = item_tr.size.x;
			const float item_height = item_tr.size.y;
			const float start_x = current_x_offset + item_width * 0.5f;
			const float start_y = current_y_offset - item_height * 0.5f;
			const float offset_x = item_width + content_children_offset;
			const float offset_y = item_height + content_children_offset;
			current_x_offset += static_cast<float>(columns) * offset_x;
			current_y_offset -= static_cast<float>(max_active_size / columns) * offset_y;

			for (uint32_t i = 0; i < max_active_size; ++i) {
				const uint16_t col = i % columns;
				const uint16_t row = i / columns;
				const float pos_x = start_x + static_cast<float>(col) * offset_x;
				const float pos_y = start_y - static_cast<float>(row) * offset_y;
				UI_Transform& child_tr = UI_ObjectManager::Instance().get(tr.children[i])->transform;
				child_tr.set_local_pos(pos_x, pos_y);
			}
		}
		else if (layout_type == LayoutType::LAYOUT_HORIZONTAL) {
			float max_element_height = 0.0f;

			for (uint32_t i = 0; i < max_active_size; ++i) {
				UI_Transform& child_tr = UI_ObjectManager::Instance().get(tr.children[i])->transform;
				child_tr.set_local_pos(current_x_offset + child_tr.size.x * 0.5f, current_y_offset - child_tr.size.y * 0.5f);
				current_x_offset += child_tr.size.x + content_children_offset;
				max_element_height = child_tr.size.y > max_element_height ? child_tr.size.y : max_element_height;
			}
			current_x_offset -= content_children_offset; // remove last offset
			current_x_offset += border_x_offset; // add border offset
			current_y_offset -= max_element_height; // adjust content height
		}
		else if (layout_type == LayoutType::LAYOUT_VERTICAL) {
			float max_element_width = 0.0f;

			for (uint32_t i = 0; i < max_active_size; ++i) {
				UI_Transform& child_tr = UI_ObjectManager::Instance().get(tr.children[i])->transform;
				child_tr.set_local_pos(current_x_offset + child_tr.size.x * 0.5f, current_y_offset - child_tr.size.y * 0.5f);
				current_y_offset -= child_tr.size.y + content_children_offset;
				max_element_width = child_tr.size.x > max_element_width ? child_tr.size.x : max_element_width;
			}
			current_y_offset += content_children_offset;
			current_y_offset -= border_y_offset;
			current_x_offset += max_element_width;
		}

		// count total content width and height
		const float total_content_width = current_x_offset - left_corner; // x_offset will be positive and left_corner is negative
		const float total_content_height = top_corner - current_y_offset; // y_offset will be negative and top_corner is positive

		// max content X offset is negative and counts as difference between <view width> and <total content width>
		// max content Y offset is positive and counts as difference between <total content height> and <view height>
		current_max_content_offset.x = tr.size.x - total_content_width;
		current_max_content_offset.y = total_content_height - tr.size.y;

		// max content X offset can't be positive and max content Y offset can't be negative (happens if content size is less than view size)
		if (current_max_content_offset.x > 0.0f) current_max_content_offset.x = 0.0f;
		if (current_max_content_offset.y < 0.0f) current_max_content_offset.y = 0.0f;

		visible_part_value.x = tr.size.x / total_content_width;
		visible_part_value.y = tr.size.y / total_content_height;

		if (auto_scroll != 0) {
			apply_auto_scroll();
		}
	}
}

void Engine::UI::ContentLayout::force_update_content() {
	force_update = true;
	update_content();
}

void Engine::UI::ContentLayout::mark_as_updated() {
	content_is_updated = true;
}



void Engine::UI::ContentLayout::_set_normalized_offset_x(float value) {
	content_offset.x = value * current_max_content_offset.x;
}

void Engine::UI::ContentLayout::_set_normalized_offset_y(float value) {
	content_offset.y = value * current_max_content_offset.y;
}

void Engine::UI::ContentLayout::apply_auto_scroll() {
	if (auto_scroll & AutoScroll::Top) {
		content_offset.y = 0.0f;
	}
	else if (auto_scroll & AutoScroll::Bottom) {
		content_offset.y = current_max_content_offset.y;
	}
	if (auto_scroll & AutoScroll::Left) {
		content_offset.x = 0.0f;
	}
	else if (auto_scroll & AutoScroll::Right) {
		content_offset.x = current_max_content_offset.x;
	}
}