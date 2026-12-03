#include "REL/Module.h"

#include "REX/W32/KERNEL32.h"

// CMake defines it from the project version; other builds fall back.
#ifndef COMMONLIB_VERSION
#	define COMMONLIB_VERSION "unknown"
#endif

namespace REL
{
	namespace
	{
		/**
		 * The license notice carried by every binary that links this library, found with `strings` or a disassembler.
		 * The constructor passes it to OutputDebugStringA: referenced code keeps it, where /OPT:REF would strip an unused constant.
		 */
		constexpr auto LICENSE_NOTICE = "CommonLibF4 " COMMONLIB_VERSION " (statically linked) is licensed under GPL-3.0-or-later with a Modding Exception.";
	}

	Module::Module()
	{
		REX::W32::OutputDebugStringA(LICENSE_NOTICE);

		if (NO_GAME) {
			// larger than the game's image, and only reserved: every address in it faults when it is used
			constexpr std::size_t size = 0x10000000;
			_filename = RUNTIMES.front();
			_filePath = _filename;
			_base = reinterpret_cast<std::uintptr_t>(REX::W32::VirtualAlloc(nullptr, size, REX::W32::MEM_RESERVE, REX::W32::PAGE_NOACCESS));
			_natvis = _base;
			_version = Version{ 1, 2, 72, 0 };
			_runtime = Runtime::VR;
			return;
		}

		const auto getFilename = [&]() {
			return REX::W32::GetEnvironmentVariableW(
				ENVIRONMENT.data(),
				_filename.data(),
				static_cast<std::uint32_t>(_filename.size()));
		};

		auto  sz = _filename.size();
		void* handle = nullptr;
		_filename.resize(getFilename());
		if (_filename.empty() || _filename.size() != sz) {
			for (auto& runtime : RUNTIMES) {
				_filename = runtime;
				handle = REX::W32::GetModuleHandleW(_filename.c_str());
				if (handle) {
					break;
				}
			}
		}
		_filePath = _filename;
		if (!handle) {
			stl::report_and_fail(
				std::format(
					"Failed to obtain module handle for: \"{0}\"."
					"You have likely renamed the executable to something unexpected. "
					"Renaming the executable back to \"{0}\" may resolve the issue."sv,
					stl::utf16_to_utf8(_filename).value_or("<unicode conversion error>"s)));
		}

		_base = reinterpret_cast<std::uintptr_t>(handle);
		_natvis = _base;

		load_version();
		load_segments();
	}

	void Module::load_version()
	{
		const auto version = GetFileVersion(_filename);
		if (version) {
			_version = *version;
			switch (_version[1]) {
			case 2:  // search for 2 in 1.2.72.0
				_runtime = Runtime::VR;
				break;
			case 11:  // 1.11.x
				_runtime = Runtime::AE;
				break;
			default:
				_runtime = (_version[2] > 163) ? Runtime::NG : Runtime::F4;
			}
			return;
		}
		stl::report_and_error(
			std::format(
				"Failed to obtain file version info for: {}\n"
				"Please contact the author of this script extender plugin for further assistance."sv,
				stl::utf16_to_utf8(_filename).value_or("<unicode conversion error>"s)));
	}

	void Module::load_segments()
	{
		const auto dosHeader = reinterpret_cast<const REX::W32::IMAGE_DOS_HEADER*>(_base);
		const auto ntHeader = stl::adjust_pointer<REX::W32::IMAGE_NT_HEADERS64>(dosHeader, dosHeader->lfanew);
		const auto sections = REX::W32::IMAGE_FIRST_SECTION(ntHeader);
		const auto size = std::min<std::size_t>(ntHeader->fileHeader.sectionCount, _segments.size());
		for (std::size_t i = 0; i < size; ++i) {
			const auto& section = sections[i];
			const auto  it = std::find_if(SEGMENTS.begin(), SEGMENTS.end(), [&](auto&& a_elem) {
                constexpr auto size = std::extent_v<decltype(section.name)>;
                const auto     len = std::min(a_elem.size(), size);
                return std::memcmp(a_elem.data(), section.name, len) == 0;
            });
			if (it != SEGMENTS.end()) {
				const auto idx = static_cast<std::size_t>(std::distance(SEGMENTS.begin(), it));
				_segments[idx] = Segment{ _base, _base + section.virtualAddress, section.virtualSize };
			}
		}
	}
}
