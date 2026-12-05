#pragma once

#include "RE/Bethesda/BSPointerHandle.h"

#ifdef ENABLE_FALLOUT_VR
namespace RE
{
	// A VR wand's ViewCaster: its activation ray, and the reference the ray is on. Fallout 4 VR only, no IDs: read off
	// Fallout4VR.exe 1.2.72 (F4VRControlsConfig names the holder and ViewCasterBase::QActivatePickRef, 0x9D0CE0). Only
	// the pick record is mapped.
	class VRViewCaster
	{
	public:
		// The primary wand's caster, null before it exists or off VR.
		[[nodiscard]] static VRViewCaster* GetPrimary()
		{
			static REL::Relocation<VRViewCaster**> holder{ REL::VariantOffset(0, 0, 0x5AC72B0) };  // VR: tested
			return holder.address() ? *holder : nullptr;
		}

		// Whether this is the primary wand's caster, by its vtable slot 2, the activation pick (VR 0x9D5780). Check it
		// before GetActivatePickRef: the record's place is known for this class only.
		[[nodiscard]] bool IsPrimaryCaster() const
		{
			const auto vtable = *reinterpret_cast<const std::uintptr_t*>(this);                        // NOLINT(performance-no-int-to-ptr)
			const auto pick = REL::VariantOffset(0, 0, 0x9D5780).address();                            // VR: tested
			return vtable && pick && *reinterpret_cast<const std::uintptr_t*>(vtable + 0x10) == pick;  // NOLINT(performance-no-int-to-ptr)
		}

		// The reference the activation ray is on, or an empty handle: what vtable slot 2 answers, the record at +0x90
		// (it starts with the handle) while the byte at +0xD0 is set.
		[[nodiscard]] ObjectRefHandle GetActivatePickRef() const
		{
			const auto self = reinterpret_cast<std::uintptr_t>(this);
			if (!*reinterpret_cast<const std::uint8_t*>(self + 0xD0)) {  // NOLINT(performance-no-int-to-ptr)
				return {};
			}
			return *reinterpret_cast<const ObjectRefHandle*>(self + 0x90);  // NOLINT(performance-no-int-to-ptr)
		}
	};
}
#endif
