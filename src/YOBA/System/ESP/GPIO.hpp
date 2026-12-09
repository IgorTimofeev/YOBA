#pragma once

#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_ESP

#include <cstdint>

namespace YOBA {
	class GPIO {
		public:
			enum class PinMode : uint8_t {
				input,
				output
			};

			static void setMode(uint8_t pin, GPIO::PinMode mode);
			static bool read(uint8_t pin);
			static void write(uint8_t pin, bool value);
			static void addInterruptHandler(uint8_t pin, void(*callback)(void* arg), void* args);
	};
}

#endif