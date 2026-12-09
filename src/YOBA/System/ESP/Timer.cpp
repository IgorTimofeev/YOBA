#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_ESP

#include <cstdio>
#include <cstring>
#include <limits>
#include <assert.h>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <driver/gpio.h>
#include <hal/gpio_ll.h>

#include <esp_heap_caps.h>
#include <esp_timer.h>
#include <esp_log.h>

#include <driver/spi_master.h>
#include <driver/i2c_master.h>

namespace YOBA {
	void Timer::delayMs(const uint32_t duration) {
		vTaskDelay(pdMS_TO_TICKS(duration));
	}

	uint64_t Timer::getTimeUs() {
		return static_cast<uint64_t>(esp_timer_get_time());
	}
}

#endif