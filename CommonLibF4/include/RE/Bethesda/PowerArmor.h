#pragma once

#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/Events.h"
#include "RE/Bethesda/HUDModes.h"

namespace RE
{
	namespace ExitPowerArmor
	{
		struct Event;
	}

	namespace PreloadPowerArmor
	{
		struct Event;
	}

	namespace PowerArmor
	{
		[[nodiscard]] inline bool ActorInPowerArmor(const Actor& a_actor)
		{
			using func_t = decltype(&ActorInPowerArmor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1176757, 2219437) };
			return func(a_actor);
		}

		// Puts the actor into the power armor frame a_furniture, as entering it does.
		inline bool SwitchToPowerArmor(Actor& a_actor, TESObjectREFR* a_furniture, bool a_unk)
		{
			using func_t = decltype(&SwitchToPowerArmor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1187476, 0) };  // VR: checked
			return func(a_actor, a_furniture, a_unk);
		}

		// Takes the actor out of a loaded power armor frame; a_processType is the engine's PROCESS_TYPE.
		inline void SwitchFromPowerArmorFurnitureLoaded(Actor& a_actor, std::uint32_t a_processType)
		{
			using func_t = decltype(&SwitchFromPowerArmorFurnitureLoaded);
			static REL::Relocation<func_t> func{ REL::RelocationID(1150710, 0) };  // VR: checked
			return func(a_actor, a_processType);
		}

		[[nodiscard]] inline bool PlayerInPowerArmor()
		{
			auto PlayerCharacter = PlayerCharacter::GetSingleton();
			return PlayerCharacter ? ActorInPowerArmor(*PlayerCharacter) : false;
		}

		[[nodiscard]] inline BGSKeyword* GetArmorKeyword()
		{
			using func_t = decltype(&GetArmorKeyword);
			static REL::Relocation<func_t> func{ REL::RelocationID(961172, 2194743) };
			return func();
		}

		[[nodiscard]] inline BGSKeyword* GetBatteryKeyword()
		{
			using func_t = decltype(&GetBatteryKeyword);
			static REL::Relocation<func_t> func{ REL::RelocationID(1493537, 2194740) };
			return func();
		}

		[[nodiscard]] inline TESAmmo* GetDefaultBatteryObject()
		{
			using func_t = decltype(&GetDefaultBatteryObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(1279247, 2194761) };
			return func();
		}

		[[nodiscard]] inline bool IsPowerArmorBattery(const TESBoundObject* a_itemData)
		{
			using func_t = decltype(&IsPowerArmorBattery);
			static REL::Relocation<func_t> func{ REL::RelocationID(1012910, 2219422) };
			return func(a_itemData);
		}

		inline void SyncFurnitureVisualsToInventory(TESObjectREFR* a_furniture, bool a_force3DUpdate, BGSInventoryItem* a_tempItemToAdd, bool a_hideCore)
		{
			using func_t = decltype(&SyncFurnitureVisualsToInventory);
			static REL::Relocation<func_t> func{ REL::RelocationID(1078979, 2219453) };
			return func(a_furniture, a_force3DUpdate, a_tempItemToAdd, a_hideCore);
		}

		inline REL::Relocation<SettingT<GameSettingCollection>*> fNewBatteryCapacity{ REL::RelocationID(1134204, 0) };  // no 1.10.984 ID known: null there
	}

	class __declspec(novtable) PowerArmorGeometry :
		public SimpleAnimationGraphManagerHolder,       // 00
		public BSTEventSink<PreloadPowerArmor::Event>,  // 18
		public BSTEventSink<ExitPowerArmor::Event>,     // 20
		public BSIntrusiveRefCounted,                   // 28
		public BSTSingletonSDM<PowerArmorGeometry>      // 2C
	{
	public:
		static constexpr auto RTTI{ RTTI::PowerArmorGeometry };
		static constexpr auto VTABLE{ VTABLE::PowerArmorGeometry };

		virtual ~PowerArmorGeometry();  // 00

		// override
		virtual void                 BackgroundTaskFinishedLoading() override;                                                                            // 01
		virtual BSEventNotifyControl ProcessEvent(const PreloadPowerArmor::Event& a_event, BSTEventSource<PreloadPowerArmor::Event>* a_source) override;  // 02
		virtual BSEventNotifyControl ProcessEvent(const ExitPowerArmor::Event& a_event, BSTEventSource<ExitPowerArmor::Event>* a_source) override;        // 03

		[[nodiscard]] static PowerArmorGeometry* GetSingleton()
		{
			static REL::Relocation<PowerArmorGeometry**> singleton{ REL::RelocationID(1365745, 2694441) };
			return *singleton;
		}

		void HidePipboyPAGeometry()
		{
			using func_t = decltype(&PowerArmorGeometry::HidePipboyPAGeometry);
			static REL::Relocation<func_t> func{ REL::RelocationID(976332, 2248877) };
			return func(this);
		}

		void ShowPipboyPAGeometry()
		{
			using func_t = decltype(&PowerArmorGeometry::ShowPipboyPAGeometry);
			static REL::Relocation<func_t> func{ REL::VariantID(19066, 2248876, 0x12FD820) };  // VR: checked (VR's own version: the image-space trigger moved into a helper)
			return func(this);
		}

		// members
		BSTValueEventSink<PipboyLightEvent>            pipboySpotLightEvent;        // 030
		BSTValueEventSink<PlayerAmmoCountEvent>        nextAmmoCount;               // 048
		BSTValueEventSink<PlayerWeaponReloadEvent>     playerReloaded;              // 068
		BSTValueEventSink<CurrentRadsDisplayMagnitude> radsCount;                   // 080
		BSTValueEventSink<CurrentRadsPercentOfLethal>  radsPercentOfLethal;         // 0A0
		BSTValueEventSink<CurrentRadiationSourceCount> radiationSourceCount;        // 0C0
		TESImageSpaceModifier*                         paPipboyEffect;              // 0E0
		NiPointer<NiNode>                              paDashDials;                 // 0E8
		NiPointer<NiNode>                              pipboyPAGlass;               // 0F0
		NiAVObject*                                    paDashLightSpot;             // 0F8
		NiAVObject*                                    paDashLightScope;            // 100
		NiAVObject*                                    paDashLightAux;              // 108
		NiAVObject*                                    paDash;                      // 110
		NiAVObject*                                    plane;                       // 118
		NiAVObject*                                    compass;                     // 120
		BSTArray<void*>                                queued3D;                    // 128
		HUDModes                                       validHUDModes;               // 140
		float                                          radiationSmoother;           // 160
		NiPointer<NiNode>                              dbHUDRain;                   // 168
		bool                                           hudRain;                     // 170
		bool                                           prevShouldBeVisible;         // 171
		bool                                           powerArmorEmergencyLightOn;  // 172
		bool                                           queueInit;                   // 173
		bool                                           prevIsFirstPerson;           // 174
		bool                                           ammoDirty;                   // 175
		bool                                           initialized;                 // 176
	};
	static_assert(sizeof(PowerArmorGeometry) == 0x178);
}
