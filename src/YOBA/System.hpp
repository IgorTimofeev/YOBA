#pragma once

// ESP-IDF
#ifdef ESP_PLATFORM
	#define YOBA_SYSTEM_MCU
	#define YOBA_SYSTEM_ESP_IDF

	#ifdef CONFIG_SPIRAM
		#define YOBA_SYSTEM_PSRAM
	#endif

	// GPIO
	#define YOBA_SYSTEM_GPIO

	// SPI
	#define YOBA_SYSTEM_SPI
	#define YOBA_SYSTEM_SPI_DEFAULT_BUS_INDEX 2
	#define YOBA_SYSTEM_SPI_MAX_FREQUENCY 80'000'000

	#ifdef CONFIG_IDF_TARGET_ESP32
		#define YOBA_SYSTEM_SPI_MAX_TRANSACTION_SIZE 48 * 1024
	#elifdef CONFIG_IDF_TARGET_ESP32S3
		#define YOBA_SYSTEM_SPI_MAX_TRANSACTION_SIZE 32 * 1024
	#else
		#define YOBA_SYSTEM_SPI_MAX_TRANSACTION_SIZE 32 * 1024
	#endif

	// I2C
	#define YOBA_SYSTEM_I2C

	#include <YOBA/System/ESP-IDF.hpp>

// Arduino
#elifdef ARDUINO
	#define YOBA_SYSTEM_MCU

	// GPIO
	#define YOBA_SYSTEM_GPIO

	// SPI
	#define YOBA_SYSTEM_SPI
	#define YOBA_SYSTEM_SPI_DEFAULT_BUS_INDEX 2
	#define YOBA_SYSTEM_SPI_MAX_FREQUENCY 80'000'000

	#ifdef CONFIG_IDF_TARGET_ESP32
		#define YOBA_SYSTEM_SPI_MAX_TRANSACTION_SIZE 48 * 1024
	#elifdef CONFIG_IDF_TARGET_ESP32S3
		#define YOBA_SYSTEM_SPI_MAX_TRANSACTION_SIZE 32 * 1024
	#else
		#define YOBA_SYSTEM_SPI_MAX_TRANSACTION_SIZE 32 * 1024
	#endif

	// I2C
	#define YOBA_SYSTEM_I2C

	// ESP32
	#ifdef ESP32
		#define YOBA_SYSTEM_ARDUINO_ESP32

		#ifdef CONFIG_SPIRAM
			#define YOBA_SYSTEM_PSRAM
		#endif

		#include <YOBA/System/Arduino/ESP32.hpp>
	#endif

// Desktop
#elif defined(WIN32)
	#define YOBA_SYSTEM_DESKTOP

	#include <YOBA/System/Desktop.hpp>
#endif

// SFML
#if __has_include(<SFML/Config.hpp>)
	#define YOBA_SYSTEM_SFML
#endif