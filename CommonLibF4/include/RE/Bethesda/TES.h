#pragma once

namespace RE
{
	// The game's world manager. Only its singleton and the player's collision are declared: its layout is not mapped.
	class __declspec(novtable) TES
	{
	public:
		[[nodiscard]] static TES* GetSingleton()
		{
			static REL::Relocation<TES**> singleton{ REL::RelocationID(1194835, 2698044) };  // VR: tested
			return *singleton;
		}

		// Whether the player's collision is off, as the console's tcl leaves it with no reference selected.
		// The game keeps it across a load until it quits.
		[[nodiscard]] static bool IsCollisionDisabled()
		{
			static REL::Relocation<bool*> collisionDisabled{ REL::RelocationID(1206662, 2689031, 1206662, 4796317) };  // VR: tested
			return *collisionDisabled;
		}

		// Flips the player's collision and applies it to the current cell's or worldspace's physics world,
		// as the console's tcl does with no reference selected.
		void ToggleCollision()
		{
			using func_t = decltype(&TES::ToggleCollision);
			static REL::Relocation<func_t> func{ REL::RelocationID(551325, 2192101) };  // VR: tested
			return func(this);
		}
	};
}
