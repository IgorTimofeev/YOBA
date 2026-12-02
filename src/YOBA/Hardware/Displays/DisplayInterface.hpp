#pragma once

#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_MCU

#include <cstdint>
#include <span>
#include <functional>

#include <YOBA/Core/Rectangle.hpp>
#include <YOBA/Core/Colors/Color.hpp>
#include <YOBA/Core/Math.hpp>

namespace YOBA {
	class Display;

	class DisplayInterface {
		public:
			virtual ~DisplayInterface() = default;

			constexpr static size_t unlimitedWriteLength = 0;

			void setup(const int8_t RSTPin);

			int8_t getRSTPin() const;
			void setRSTPinState(const bool state) const;
			void toggleRSTPin(uint32_t delayAfterLowMs, uint32_t delayAfterHighMs) const;

			size_t getMaxWriteLength() const;
			// Use DisplayInterface::unlimitedWriteLength if writing limit shouldn't be applied
			void setMaxWriteLength(const size_t value);

			virtual bool write(const uint8_t data) = 0;
			virtual bool write(const std::span<const uint8_t> data) = 0;
			virtual bool writeCommand(const uint8_t command) = 0;

			virtual void flush(
				const Display* display,
				const Rectangle& bounds,
				const std::span<const uint8_t> pixelData,
				const std::function<void(const Rectangle& chunkBounds, const std::span<const uint8_t> chunkData)>& chunkWriter
			);

		protected:
			int8_t _RSTPin = -1;
			size_t _maxWriteLength = unlimitedWriteLength;
	};
}

#endif
