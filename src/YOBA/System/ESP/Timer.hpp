#pragma once

#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_ESP

#include <cstdint>
#include <functional>
#include <span>
#include <cassert>

#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>
#include <freertos/task.h>

#include <driver/gpio.h>

#include <driver/spi_master.h>
#include <driver/i2c_master.h>

#include <esp_attr.h>
#include <esp_log.h>

namespace YOBA {
	class Timer {
		public:
			static void delayMs(uint32_t duration);
			static uint64_t getTimeUs();
	};
}

#endif