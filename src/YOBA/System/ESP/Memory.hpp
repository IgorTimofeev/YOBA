#pragma once

#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_ESP

#include <cstdint>

namespace YOBA {
	class Memory {
		public:
			static void reallocate(
				uint8_t*& buffer,
				const size_t length

				#ifdef YOBA_SYSTEM_PSRAM
					, const bool usePSRAM
				#endif
			);
	};
}

#endif