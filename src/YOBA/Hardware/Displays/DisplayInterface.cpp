#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_MCU

#include <YOBA/Hardware/Displays/Display.hpp>
#include <YOBA/Hardware/Displays/DisplayInterface.hpp>

namespace YOBA {
	void DisplayInterface::setup(const int8_t RSTPin) {
		_RSTPin = RSTPin;

		// RST pin
		if (_RSTPin >= 0) {
			GPIO::setMode(_RSTPin, GPIO::PinMode::output);
			GPIO::write(_RSTPin, true);
		}
	}

	int8_t DisplayInterface::getRSTPin() const {
		return _RSTPin;
	}

	void DisplayInterface::setRSTPinState(const bool state) const {
		GPIO::write(_RSTPin, state);
	}

	void DisplayInterface::toggleRSTPin(const uint32_t delayAfterLowMs, const uint32_t delayAfterHighMs) const {
		setRSTPinState(false);
		Timer::delayMs(delayAfterLowMs);

		setRSTPinState(true);
		Timer::delayMs(delayAfterHighMs);
	}

	size_t DisplayInterface::getMaxWriteLength() const {
		return _maxWriteLength;
	}

	void DisplayInterface::setMaxWriteLength(const size_t value) {
		_maxWriteLength = value;
	}

	void DisplayInterface::flush(
		const Display* display,
		const Rectangle& bounds,
		const std::span<const uint8_t> pixelData,
		const std::function<void(const Rectangle& chunkBounds, const std::span<const uint8_t> chunkPixelData)>& chunkWriter
	) {
		if (pixelData.size() <= _maxWriteLength) {
			chunkWriter(bounds, pixelData);

			return;
		}

		// Calculus-schmalculus
		const size_t chunkCount = Math::divideCeiling(pixelData.size(), _maxWriteLength);
		const auto chunkHeight = bounds.getHeight() / chunkCount;
		const size_t chunkLineSize = bounds.getWidth() * Color::getBytesPerModel(display->getColorModel());
		const size_t chunkSize = chunkHeight * chunkLineSize;

		auto chunkPtr = pixelData.data();
		int32_t chunkY = bounds.getY();

		// Writing chunks [0; last - 1], since last one can be partial with its own size
		{
			const int32_t chunkCountExceptLast = static_cast<int32_t>(chunkCount) - 1;

			for (size_t chunkIndex = 0; chunkIndex < chunkCountExceptLast; chunkIndex++) {
				chunkWriter(
					Rectangle(0, chunkY, bounds.getWidth(), chunkHeight),
					{ chunkPtr, chunkSize }
				);

				chunkY += chunkHeight;
				chunkPtr += chunkSize;
			}
		}

		// Writing last chunk
		const auto dataEndPtr = pixelData.data() + pixelData.size() - 1;

		if (chunkPtr <= dataEndPtr) {
			chunkWriter(
				Rectangle(0, chunkY, bounds.getWidth(), bounds.getHeight() - chunkY),
				{ chunkPtr, static_cast<size_t>(dataEndPtr - chunkPtr + 1) }
			);
		}
	}
}

#endif
