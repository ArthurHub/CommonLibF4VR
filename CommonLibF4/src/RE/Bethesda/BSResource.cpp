#include "RE/Bethesda/BSResource.h"

namespace RE
{
	namespace BSResource
	{
		ErrorCode GetOrCreateStream(const char* a_fileName, BSTSmartPointer<Stream>& a_result, bool a_writable, Location* a_optionalStart)
		{
			using func_t = decltype(&GetOrCreateStream);
			static REL::Relocation<func_t> func{ REL::VariantID(1143155, 2269490, 0x1BFC850) };
			return func(a_fileName, a_result, a_writable, a_optionalStart);
		}
	}
}
