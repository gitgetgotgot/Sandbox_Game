#include "UI/UI_Component.h"
#include "UI/UI_ObjectManager.h"

void Engine::UI::UI_ComponentBase::update_render_queue(UI_RenderContext& c, UI_RenderState& s, uint32_t index_count) {
	UI_RenderEntry& last_entry = c.render_queue.back();
	const bool same_rect = s.clip_rect_id == last_entry.clip_rect_id;
	const bool same_content_offset = s.content_offset_id == last_entry.content_offset_id;

	if (same_rect && same_content_offset && render_type == last_entry.render_type)
		last_entry.index_count += index_count;	
	else
		c.render_queue.emplace_back(render_type, index_count, s.clip_rect_id, s.content_offset_id, !same_rect, !same_content_offset);
}

void Engine::UI::UI_ComponentBase::set_interactable(bool state) {
	if (state) flags |= CompFlags::Interactable;
	else flags &= ~CompFlags::Interactable;
}

void Engine::UI::UI_ComponentBase::set_visible(bool state) {
	if (state) flags |= CompFlags::Visible;
	else flags &= ~CompFlags::Visible;
}

void Engine::UI::UI_ComponentBase::set_block_input(bool state) {
	if (state) flags |= CompFlags::BlocksInput;
	else flags &= ~CompFlags::BlocksInput;
}

void Engine::UI::UI_ComponentBase::mark_dirty() {
	if (flags & CompFlags::Dirty) return;
	flags |= CompFlags::Dirty;
	UI_ObjectManager::Instance().mark_dirty_component(object_id);
}