#pragma once
#include <cstdint>

namespace Engine::UI {
	struct UI_Behaviour_VTable {
		void(*on_pointer_enter)(void*) = nullptr;
		void(*on_pointer_hover)(void*) = nullptr;
		void(*on_pointer_exit)(void*) = nullptr;
		void(*on_MLB_down)(void*) = nullptr;
		void(*on_MLB_held)(void*) = nullptr;
		void(*on_MLB_up)(void*) = nullptr;
		void(*on_MRB_down)(void*) = nullptr;
		void(*on_MRB_held)(void*) = nullptr;
		void(*on_MRB_up)(void*) = nullptr;
		void(*destroy)(void*) = nullptr;
	};

	class UI_BehaviourBase {
	public:
		enum StateFlag : uint8_t {
			None = 0,
			Pointed = 1 << 0,
			MLB_Down = 1 << 1,
			MRB_Down = 1 << 2
		};
		uint8_t flags = 0;
	};

	template<typename Derived>
	class UI_Behaviour : public UI_BehaviourBase {
	public:
		static UI_Behaviour_VTable* get_vt() {
			static UI_Behaviour_VTable vt{
				[] { if constexpr (requires(Derived d) { d.On_Pointer_Enter(); }) return +[](void* p) { static_cast<Derived*>(p)->On_Pointer_Enter(); }; else return nullptr; }(),
				[] { if constexpr (requires(Derived d) { d.On_Pointer_Hover(); }) return +[](void* p) { static_cast<Derived*>(p)->On_Pointer_Hover(); }; else return nullptr; }(),
				[] { if constexpr (requires(Derived d) { d.On_Pointer_Exit();  }) return +[](void* p) { static_cast<Derived*>(p)->On_Pointer_Exit();  }; else return nullptr; }(),
				[] { if constexpr (requires(Derived d) { d.On_MLB_Down();  }) return +[](void* p) { static_cast<Derived*>(p)->On_MLB_Down();  }; else return nullptr; }(),
				[] { if constexpr (requires(Derived d) { d.On_MLB_Held();  }) return +[](void* p) { static_cast<Derived*>(p)->On_MLB_Held();  }; else return nullptr; }(),
				[] { if constexpr (requires(Derived d) { d.On_MLB_Up();	   }) return +[](void* p) { static_cast<Derived*>(p)->On_MLB_Up();    }; else return nullptr; }(),
				[] { if constexpr (requires(Derived d) { d.On_MRB_Down();  }) return +[](void* p) { static_cast<Derived*>(p)->On_MRB_Down();  }; else return nullptr; }(),
				[] { if constexpr (requires(Derived d) { d.On_MRB_Held();  }) return +[](void* p) { static_cast<Derived*>(p)->On_MRB_Held();  }; else return nullptr; }(),
				[] { if constexpr (requires(Derived d) { d.On_MRB_Up();    }) return +[](void* p) { static_cast<Derived*>(p)->On_MRB_Up();    }; else return nullptr; }(),
				[](void* p) { delete static_cast<Derived*>(p); }
			};
			return &vt;
		}
	};
}