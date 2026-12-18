#include "UI/Widgets/ScrollView.h"
#include "UI/UI_CompManager.h"

void Engine::UI::ScrollView::set_mouse_wheel_scroll_speed(float speed) {
	mouse_wheel_scroll_speed = speed;
}

void Engine::UI::ScrollView::bind_content(UI_Component_Ptr<ContentLayout>& c) {
	content_layout = c;
}

void Engine::UI::ScrollView::bind_vertical_scrollbar(UI_Component_Ptr<ScrollBar>& sb) {
	this->scrollbar_Y = sb;
	scrollbar_Y->on_value_changed.set_callback_method<ContentLayout, &ContentLayout::_set_normalized_offset_y>(content_layout.operator->());
}

void Engine::UI::ScrollView::bind_horizontal_scrollbar(UI_Component_Ptr<ScrollBar>& sb) {
	this->scrollbar_X = sb;
	scrollbar_X->on_value_changed.set_callback_method<ContentLayout, &ContentLayout::_set_normalized_offset_x>(content_layout.operator->());
}

void Engine::UI::ScrollView::reset_scrollbar_callbacks() {
	if (scrollbar_X) {
		scrollbar_X->on_value_changed.set_callback_method<ContentLayout, &ContentLayout::_set_normalized_offset_x>(content_layout.operator->());
	}
	if (scrollbar_Y) {
		scrollbar_Y->on_value_changed.set_callback_method<ContentLayout, &ContentLayout::_set_normalized_offset_y>(content_layout.operator->());
	}
}

void Engine::UI::ScrollView::_update() {
	auto* cl = content_layout.operator->();

	// update scrollbars thumbs if possible
	if (cl && cl->content_is_updated) {
		if (has_horizontal_scrollbar && scrollbar_X) {
			scrollbar_X->set_thumb_size_ratio(cl->visible_part_value.x);
		}
		if (has_vertical_scrollbar && scrollbar_Y) {
			scrollbar_Y->set_thumb_size_ratio(cl->visible_part_value.y);
		}
	}
}