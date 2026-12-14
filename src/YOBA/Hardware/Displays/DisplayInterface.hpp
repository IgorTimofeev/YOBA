#pragma once

#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_MCU

#include <cstdint>
#include <span>
#include <limits>
#include <functional>

#include <YOBA/Core/Rectangle.hpp>

namespace YOBA {
	class Display;

	class DisplayInterface {
		public:
			virtual ~DisplayInterface() = default;

			void setup(const int8_t RSTPin);

			int8_t getRSTPin() const;
			void setRSTPinState(const bool state) const;
			void toggleRSTPin(uint32_t delayAfterLowMs, uint32_t delayAfterHighMs) const;

			virtual size_t getMaxTransferSize() const = 0;

			virtual bool waitForAll() = 0;
			virtual bool write(const uint8_t data) = 0;
			virtual bool write(const std::span<const uint8_t> data) = 0;
			virtual bool writeCommand(const uint8_t command) = 0;

			virtual void writeByChunks(
				const Display* display,
				const Rectangle& bounds,
				const std::span<const uint8_t> pixelData,
				const std::function<void(
					const size_t chunkIndex,
					const size_t chunkCount,
					const Rectangle& chunkBounds,
					const std::span<const uint8_t> chunkData,
					void* arg
				)>& chunkWriter,
				void* arg
			);

		protected:
			int8_t _RSTPin = -1;
	};
}

#endif
