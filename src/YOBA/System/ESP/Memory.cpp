#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_ESP

#include <YOBA/System/ESP/Memory.hpp>

#include <assert.h>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include <esp_heap_caps.h>
#include <esp_timer.h>
#include <esp_log.h>

namespace YOBA {
	void Memory::reallocate(
		uint8_t*& buffer,
		const size_t length

		#ifdef YOBA_SYSTEM_PSRAM
			, const bool usePSRAM
		#endif
	) {
		if (buffer)
			heap_caps_free(buffer);

		#ifdef YOBA_SYSTEM_PSRAM
			buffer = static_cast<uint8_t*>(heap_caps_malloc(
				length,
				usePSRAM
					? (MALLOC_CAP_SPIRAM | MALLOC_CAP_DMA | MALLOC_CAP_CACHE_ALIGNED)
					: (MALLOC_CAP_DMA | MALLOC_CAP_CACHE_ALIGNED)
			));

		#else
			buffer = static_cast<uint8_t*>(heap_caps_malloc(length, MALLOC_CAP_DMA | MALLOC_CAP_CACHE_ALIGNED));

		#endif

		assert(buffer != nullptr && "Failed to allocate memory");
	}
}

#endif