# -----Base Engine-----

** add .pack conversion for multiple .png textures
** remake json load for objects and entities in their classes and factory interface

? add auto-repeat input while holding for some keys (left, right, backspace, etc.)
? mutex lock in Sprite and Audio loaders (Mutex is locked for each resource that is added from file.
	They can be uploaded first in a local vector, then should lock mutex and transfer all resources from vector to manager.
	Maybe locking mutex for a huge amount of objects from one file is not the best idea, so i can leave it for now)
? DeltaTime can be given as a parameter for update() method in different systems, instead of taking it directly in .cpp files from Engine::Util::TimeManager as static field
	(but for now taking it directly from manager is more simple)
? turn off exceptions completely from program and use only std::error_code + custom success results
? engine API for modding and tools for data parcing

# -----Base Game-----

** UI:
	** add EntityNameText to pop-up in HUD when cursor enters enemy's collider

** Player (move, physics, basic world/entity interaction, sounds):
	** player can move right/left, jump, go down from the platforms
	** usable tools and weapons, pickaxe, sword, etc.
	** update player flags in vector (each frame) and use sort (because binary search is used in crafting system), notify crafting system only if flags were added/removed
	** collision with entities and world tiles

** World (lighting, background?)
	** everything is clear here

** Entities (move, physics, spawn?, drop, sounds), also rework shaders and system init()
	** everything is clear here

** Lighting system:
	** make one huge lighting SSBO buffer for lighting, probably for 16 chunks at the same time
	** light is updated dynamically and when new chunks load
	** use this data from SSBO by calculating chunk coords in which tile/entity is placed

# -----Vulkan Implementation-----

** correct scissor rect Y for clipping
** check shaders code for bindings
? maybe check error_code for texture objects later

# descriptor bindings (should be unique in shader (0, 1, 2, ..., but no 0 two times, etc.)):

	UI:
		1) sampler2DArray = 0 (in 2 shader pairs),
		2) UI_UB = 1 (in 3 shader pairs).
	World:
		1) sampler2dArray = 0 (in 1 shader pair),
		2) World_UB = 2 (in 1 shader pair)
	Entities:
		1) sampler2dArray = 0 (in 1 shader pair),
		2) SSBO = 1 (in 1 shader pair) [conflict with UI_UB in set 0]
		2) World_UB = 2 (in 1 shader pair)
	Ambient:
		1) sampler2dArray = 0 (in 1 shader pair),
		3) World_UB = 2 (in 1 shader pair)

# BUGS & PROBLEMS

* after changing res to 4k and saving changes, height is not 2160p but 2130p
* should add correct world loading for specific objects and their components!!!