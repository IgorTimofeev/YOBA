#pragma once

// ESP-IDF
#ifdef ESP_PLATFORM
	#include <sdkconfig.h>

	#define YOBA_SYSTEM_MCU
	#define YOBA_SYSTEM_ESP

	// GPIO
	#define YOBA_SYSTEM_GPIO

	// SPI
	#define YOBA_SYSTEM_SPI
	#define YOBA_SYSTEM_SPI_DEFAULT_BUS_INDEX 2
	#define YOBA_SYSTEM_SPI_MAX_FREQUENCY 80'000'000

	// PSRAM
	#ifdef CONFIG_SPIRAM
		#define YOBA_SYSTEM_PSRAM
	#endif

	// I2C
	#define YOBA_SYSTEM_I2C
#endif
