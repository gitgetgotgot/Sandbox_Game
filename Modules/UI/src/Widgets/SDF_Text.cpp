#include "UI/Widgets/SDF_Text.h"
#include "UI/UI_ObjectManager.h"
#include <Resources/FontManager.h>

void Engine::UI::SDF_Text::_update_buffer_data(UI_RenderContext& c, UI_RenderState& s) {
	if (text.empty()) return;
	size_t text_size = text.size();
	update_render_queue(c, s, 6 * text_size);
	c.sdf_text_buffer.insert(c.sdf_text_buffer.end(), text_vertices.begin(), text_vertices.begin() + text_size * 4);
}

void Engine::UI::SDF_Text::_update_data() {
	if (!(flags & CompFlags::Dirty)) return;
	flags &= ~CompFlags::Dirty;
	if (text.empty()) return;
	
	UI_Object* obj = UI_ObjectManager::Instance().get(object_id);
	UI_Transform& tr = obj->transform;

	if (dirty_mask & TextMask::TEXT) {
		Engine::Resource::Font& font = Engine::Resource::FontManager::Instance().get_font(text_font_id);
		size_t text_size = text.size();

		// get text lines
		std::vector<TextLineInfo> text_lines;

		const float MAX_LINE_LENGTH = text_flags & TextFlags::UseWrap ? tr.size.x : std::numeric_limits<float>().max();
		float max_line_width = 0.0f;
		
		uint32_t line_start_index = 0;
		uint32_t last_part_end_index = 0;
		float current_line_length = 0.0f;
		float last_part_length = 0.0f;
		for (uint32_t i = 0; i < text_size; ++i) {
			const char& c = text[i];
			if (c == '\0') { //just for safety
				text_size = i;
				text.erase(i);
				break;
			}
			if (c == ' ' || c == '\t') { // SPACE or TAB found -> last_part_length is known
				if (c == '\t')
					last_part_length += 4.0f * font.glyphsData[0].advance_normalized * text_height; //use 4 times space advance
				else
					last_part_length += font.glyphsData[0].advance_normalized * text_height; //use space advance

				current_line_length += last_part_length;
				last_part_length = 0.0f;
				last_part_end_index = i; // remember end index of part where TAB or SPACE is located currently
			}
			else if (c == '\n') { //end of line or string -> place new line
				current_line_length += last_part_length;
				text_lines.emplace_back(TextLineInfo{ std::string_view(text.begin() + line_start_index, text.begin() + i), current_line_length });
				max_line_width = current_line_length > max_line_width ? current_line_length : max_line_width;
				current_line_length = 0.0f;
				last_part_length = 0.0f;
				line_start_index = i + 1;
			}
			else { // any other glyph -> just take its advance and add to part_length
				last_part_length += font.glyphsData[(uint32_t)c - 32U].advance_normalized * text_height;
			}

			if (current_line_length > 0.0f && current_line_length + last_part_length >= MAX_LINE_LENGTH) {
				text_lines.emplace_back(TextLineInfo{ std::string_view(text.begin() + line_start_index, text.begin() + last_part_end_index), current_line_length });
				line_start_index = last_part_end_index + 1;
				max_line_width = current_line_length > max_line_width ? current_line_length : max_line_width;
				current_line_length = 0.0f;
			}
		}
		if (line_start_index < text_size) {
			current_line_length += last_part_length;
			text_lines.emplace_back(TextLineInfo{ std::string_view(text.begin() + line_start_index, text.begin() + text_size), current_line_length });
			max_line_width = current_line_length > max_line_width ? current_line_length : max_line_width;
		}
		// count total text height and resize widget logic height if needed
		const float text_line_height = (font.ascender - font.descender) * text_height;
		const float text_TOTAL_HEIGHT = text_lines.size() * text_line_height;
		measured_size = { max_line_width, text_TOTAL_HEIGHT };
		
		if (text_flags & TextFlags::WidgetSizeAdapt) {
			if (text_flags & TextFlags::UseWrap)
				tr.size = { MAX_LINE_LENGTH, text_TOTAL_HEIGHT };
			else
				tr.size = { max_line_width, text_TOTAL_HEIGHT };
		}

		const float start_global_x = tr.size.x * (0.5f - tr.pivot.x);
		const float start_global_y = tr.size.y * (0.5f - tr.pivot.y);
		float start_y, start_x;
		float x0, x1, y0, y1;
		float x_offset = 0;
		float y_offset = 0;

		// resize buffer if needed
		if (text_vertices.size() < text_size * 4) {
			text_vertices.resize(text_size * 4 + 40);
		}

		start_y = start_global_y + font.descender * text_height;
		if (alignment & 1U << 5) { // Bottom Y
			start_y += -tr.size.y * 0.5f + text_TOTAL_HEIGHT - text_line_height * 0.5f;
		}
		else if (alignment & 1U << 3) { // Top Y
			start_y += tr.size.y * 0.5f - text_line_height * 0.5f;
		}
		else { // Middle Y
			start_y += (text_TOTAL_HEIGHT - text_line_height) * 0.5f;
		}

		// build text buffer using lines
		UI_Text_Vertex2f* v_buf = text_vertices.data();
		for (auto& line_info : text_lines) {
			if (alignment & 1U << 2) { // Left X
				start_x = start_global_x - tr.size.x * 0.5f;
			}
			else if (alignment & 1U << 1) { // Center X
				start_x = start_global_x - line_info.total_length * 0.5f;
			}
			else { // Right X
				start_x = start_global_x + tr.size.x * 0.5f - line_info.total_length;
			}
			x_offset = 0.0f;

			for (auto& c : line_info.line) {
				if (c == '\t') {
					x_offset += font.glyphsData[0].advance_normalized * text_height * 4.0f;
					continue;
				}
				Engine::Resource::Font::GlyphData& glyph = font.glyphsData[(uint32_t)c - 32U];

				x0 = start_x + x_offset + glyph.bearingX_normalized * text_height;
				x1 = x0 + glyph.width_normalized * text_height;

				y0 = start_y + y_offset + (glyph.bearingY_normalized - glyph.height_normalized) * text_height;
				y1 = y0 + glyph.height_normalized * text_height;

				v_buf[0].local_pos = { x0, y0 }; v_buf[0].UV = { glyph.U0, glyph.V0 }; v_buf[0].color = color; v_buf[0].global_pos = tr.global_pos;
				v_buf[1].local_pos = { x0, y1 }; v_buf[1].UV = { glyph.U0, glyph.V1 }; v_buf[1].color = color; v_buf[1].global_pos = tr.global_pos;
				v_buf[2].local_pos = { x1, y1 }; v_buf[2].UV = { glyph.U1, glyph.V1 }; v_buf[2].color = color; v_buf[2].global_pos = tr.global_pos;
				v_buf[3].local_pos = { x1, y0 }; v_buf[3].UV = { glyph.U1, glyph.V0 }; v_buf[3].color = color; v_buf[3].global_pos = tr.global_pos;
				v_buf += 4;

				x_offset += text_height * glyph.advance_normalized;
			}
			y_offset -= text_line_height;
		}
	}
	else if (dirty_mask & TextMask::TRANSFORM) { // update global_pos only if text was not updated
		UI_Text_Vertex2f* v_buf = text_vertices.data();
		size_t size = text.size() * 4;
		for (size_t i = 0; i < size; ++i) {
			v_buf++->global_pos = tr.global_pos;
		}
	}
	if (dirty_mask & TextMask::COLOR) {
		UI_Text_Vertex2f* v_buf = text_vertices.data();
		size_t size = text.size() * 4;
		for (size_t i = 0; i < size; ++i) {
			v_buf++->color = color;
		}
	}

	dirty_mask = TextMask::CLEAN;
}

void Engine::UI::SDF_Text::set_text(const std::string& text) {
	this->text = text;
	mark_dirty();
	dirty_mask |= TextMask::TEXT;
}

void Engine::UI::SDF_Text::set_text(std::string_view text) {
	this->text = text;
	mark_dirty();
	dirty_mask |= TextMask::TEXT;
}

void Engine::UI::SDF_Text::set_text(const char* text) {
	this->text = text;
	mark_dirty();
	dirty_mask |= TextMask::TEXT;
}

void Engine::UI::SDF_Text::set_text_height(float height) {
	text_height = height;
	mark_dirty();
	dirty_mask |= TextMask::TEXT;
}

void Engine::UI::SDF_Text::set_color(float r, float g, float b, float a) {
	color.x = r; color.y = g; color.z = b; color.w = a;
	mark_dirty();
	dirty_mask |= TextMask::COLOR;
}

void Engine::UI::SDF_Text::set_color(const glm::vec4& color) {
	set_color(color.x, color.y, color.z, color.w);
}

void Engine::UI::SDF_Text::set_alignment(TextAlign alignment) {
	this->alignment = alignment;
	mark_dirty();
	dirty_mask |= TextMask::TEXT;
}

void Engine::UI::SDF_Text::set_widget_size_adapt(bool state) {
	if (state) text_flags |= TextFlags::WidgetSizeAdapt;
	else text_flags &= ~TextFlags::WidgetSizeAdapt;
	mark_dirty();
	dirty_mask |= TextMask::TEXT;
}

void Engine::UI::SDF_Text::set_wrap(bool state) {
	if (state) text_flags |= TextFlags::UseWrap;
	else text_flags &= ~TextFlags::UseWrap;
	mark_dirty();
	dirty_mask |= TextMask::TEXT;
}

void Engine::UI::SDF_Text::force_update() {
	flags |= CompFlags::Dirty;
	_update_data();
}

void Engine::UI::SDF_Text::add_char_to_text(const char c, uint32_t pos) {
	text.insert(text.begin() + pos, c);
	mark_dirty();
	dirty_mask |= TextMask::TEXT;
}

void Engine::UI::SDF_Text::remove_char_from_text(uint32_t pos) {
	text.erase(text.begin() + pos);
	mark_dirty();
	dirty_mask |= TextMask::TEXT;
}

float Engine::UI::SDF_Text::get_char_offset(uint32_t char_index) {
	if (text.empty()) return text_height * 0.1f;
	Engine::Resource::Font& font = Engine::Resource::FontManager::Instance().get_font(text_font_id);
	float offset = font.glyphsData[(uint32_t)text[0] - 32U].bearingX_normalized * text_height + text_height * 0.1f;
	for (uint32_t i = 0; i < char_index; i++) {
		offset += font.glyphsData[(uint32_t)text[i] - 32U].advance_normalized * text_height;
	}
	return offset;
}