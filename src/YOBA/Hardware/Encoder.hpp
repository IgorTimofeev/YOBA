#pragma once

#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_GPIO

#include <functional>
#include <cstdint>
#include <cmath>
#include <atomic>

#include <YOBA/Hardware/HID.hpp>
#include <YOBA/Core/Events/Event.hpp>

#include <esp_attr.h>

namespace YOBA {
	// -------------------------------- Value changed event --------------------------------

	class EncoderValueChangedEvent : public Event {
		public:
			explicit EncoderValueChangedEvent(int16_t deltaPerSecond);

			static uint16_t typeID;

			int16_t getDPS() const;

			template<typename TValue>
			TValue getDPSFactor(uint16_t check1, TValue value1, TValue valueElse);

			template<typename TValue>
			TValue getDPSFactor(uint16_t check1, TValue check2, TValue value1, TValue value2, TValue valueElse);

		private:
			int16_t _DPS;
	};

	template<typename TValue>
	TValue EncoderValueChangedEvent::getDPSFactor(uint16_t check1, TValue value1, TValue valueElse) {
		TValue value;

		if (std::abs(_DPS) >= check1) {
			value = value1;
		}
		else {
			value = valueElse;
		}

		return _DPS >= 0 ? value : -value;
	}

	template<typename TValue>
	TValue EncoderValueChangedEvent::getDPSFactor(uint16_t check1, TValue check2, TValue value1, TValue value2, TValue valueElse) {
		const auto absRPS = std::abs(_DPS);
		TValue value;

		if (absRPS >= check2) {
			value = value2;
		}
		else if (absRPS >= check1) {
			value = value1;
		}
		else {
			value = valueElse;
		}

		return _DPS >= 0 ? value : -value;
	}

	// -------------------------------- Encoder --------------------------------

	class Encoder : public HID {
		public:
			Encoder(uint8_t aPin, uint8_t bPin);

			virtual void setup();
			void tick() override;

			uint16_t getMinimumDelta() const;
			void setMinimumDelta(uint16_t value);
			uint16_t getDelta() const;

		private:
			uint8_t _aPin;
			uint8_t _bPin;
			uint64_t _oldValueTime = 0;
			uint16_t _minimumDelta = 0;

			volatile uint8_t _oldAB = 0;
			std::atomic<int16_t> _delta { 0 };

			static IRAM_ATTR void ABInterruptHandler(void* arg);
			IRAM_ATTR void onInterrupt();
			IRAM_ATTR uint8_t readAB() const;
	};

	// -------------------------------- Push down event --------------------------------

	class PushButtonEncoderDownEvent : public Event {
		public:
			explicit PushButtonEncoderDownEvent();

			static uint16_t typeID;
	};

	// -------------------------------- Push up event --------------------------------

	class PushButtonEncoderUpEvent : public Event {
		public:
			explicit PushButtonEncoderUpEvent();

			static uint16_t typeID;
	};

	// -------------------------------- PushButtonEncoder --------------------------------

	class PushButtonEncoder : public Encoder {
		public:
			PushButtonEncoder(uint8_t aPin, uint8_t bPin, uint8_t swPin);

			void setup() override;
			void tick() override;
			bool isPressed() const;

		private:
			uint8_t _swPin;

			bool _oldPressed = false;
			bool _pressed = false;

			void readPressed();
			static void swInterruptHandler(void* args);
	};
}

#endif