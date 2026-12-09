#pragma once

// Arduino
#ifdef ARDUINO
	#define YOBA_SYSTEM_MCU
	#define YOBA_SYSTEM_ARDUINO

	// ESP32
	#ifdef ESP_PLATFORM
		#include <YOBA/System/ESP/Generic.hpp>
	#endif

// ESP-IDF
#elif ESP_PLATFORM
	#include <YOBA/System/ESP/Generic.hpp>

	#include <YOBA/System/ESP/Timer.hpp>
	#include <YOBA/System/ESP/Memory.hpp>
	#include <YOBA/System/ESP/GPIO.hpp>
	#include <YOBA/System/ESP/SPI.hpp>
	#include <YOBA/System/ESP/I2C.hpp>

// Desktop
#elif defined(WIN32)
	#define YOBA_SYSTEM_DESKTOP

	#include <YOBA/System/Desktop/Memory.hpp>
	#include <YOBA/System/Desktop/Timer.hpp>
#endif

// SFML
#if __has_include(<SFML/Config.hpp>)
	#define YOBA_SYSTEM_SFML
#endif