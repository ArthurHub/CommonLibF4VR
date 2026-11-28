#pragma once

#include "RE/Bethesda/TESObjectREFRs.h"

namespace RE
{
	class Actor;

	namespace CombatFormulas
	{
		[[nodiscard]] inline float GetWeaponDisplayAccuracy(const BGSObjectInstanceT<TESObjectWEAP>& a_weapon, Actor* a_actor)
		{
			using func_t = decltype(&CombatFormulas::GetWeaponDisplayAccuracy);
			static REL::Relocation<func_t> func{ REL::RelocationID(1137654, 2209049) };
			return func(a_weapon, a_actor);
		}

		[[nodiscard]] inline float GetWeaponDisplayDamage(const BGSObjectInstanceT<TESObjectWEAP>& a_weapon, const TESAmmo* a_ammo, float a_condition)
		{
			using func_t = decltype(&CombatFormulas::GetWeaponDisplayDamage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1431014, 2209046) };
			return func(a_weapon, a_ammo, a_condition);
		}

		[[nodiscard]] inline float GetWeaponDisplayRange(const BGSObjectInstanceT<TESObjectWEAP>& a_weapon)
		{
			using func_t = decltype(&CombatFormulas::GetWeaponDisplayRange);
			static REL::Relocation<func_t> func{ REL::RelocationID(1324037, 2209047) };
			return func(a_weapon);
		}

		[[nodiscard]] inline float GetWeaponDisplayRateOfFire(const TESObjectWEAP& a_weapon, const TESObjectWEAP::InstanceData* a_data)
		{
			using func_t = decltype(&CombatFormulas::GetWeaponDisplayRateOfFire);
			static REL::Relocation<func_t> func{ REL::RelocationID(1403591, 2209048) };
			return func(a_weapon, a_data);
		}

		[[nodiscard]] inline double CalculateAimModelWobble(Actor* a_actor)
		{
			using func_t = decltype(&CombatFormulas::CalculateAimModelWobble);
			static REL::Relocation<func_t> func{ REL::RelocationID(211411, 2209001) };
			return func(a_actor);
		}
	}
}
