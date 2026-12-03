#pragma once
#include "UI/UI_Comp_Ptr.h"
#include "UI/Widgets/ScrollBar.h"
#include "UI/Widgets/ContentLayout.h"

namespace Engine::UI {
	class ScrollView : public UI_Component<ScrollView> {
		friend class UI_BehaviourSystem;
		friend class Canvas;
	public:
		ScrollView() = default;
		ScrollView(uint32_t object_id) :
			UI_Component(object_id, UI_Component_Type::UI_SCROLL_VIEW, UI_Render_Type::UI_NONE) {
		}
		~ScrollView() = default;

		void set_mouse_wheel_scroll_speed(float speed);
		void bind_content(UI_Component_Ptr<ContentLayout>& c);
		void bind_vertical_scrollbar(UI_Component_Ptr<ScrollBar>& sb);
		void bind_horizontal_scrollbar(UI_Component_Ptr<ScrollBar>& sb);
		void reset_scrollbar_callbacks();

		bool has_vertical_scrollbar = false;
		bool has_horizontal_scrollbar = false;
		bool uses_clipping = true;
	private:
		void _update();
		bool _is_pointed = false;
		bool _is_pressed = false;
		float mouse_wheel_scroll_speed = 0.1f;

		UI_Component_Ptr<ContentLayout> content_layout;
		UI_Component_Ptr<ScrollBar> scrollbar_X;
		UI_Component_Ptr<ScrollBar> scrollbar_Y;
	};
}