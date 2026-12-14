#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_MCU

#include <YOBA/Hardware/Displays/Display.hpp>
#include <YOBA/Hardware/Displays/DisplayInterface.hpp>
#include <YOBA/Core/Math.hpp>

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

	void DisplayInterface::writeByChunks(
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
	) {
		if (pixelData.size() <= getMaxTransferSize()) {
			chunkWriter(
				0,
				1,
				bounds,
				pixelData,
				arg
			);

			return;
		}

		// How many chunks required to process entire pixel buffer (rounded up)
		size_t chunkCount = Math::divideCeiling(pixelData.size(), getMaxTransferSize());

		// Chunk height in pixels (rounded down)
		const size_t chunkHeight = bounds.getHeight() / chunkCount;

		// How many chunks of this height required to cover entire display (rounded up)
		// We need this shit for cases when maxTransferSize have some weird values like 4092, 31341 or so
		// I.e. when we can't simply divide pixelDataSize by maxTransferSize and get some reasonable results
		chunkCount = Math::divideCeiling(static_cast<size_t>(bounds.getHeight()), chunkHeight);

		// How thicc the single chunk is
		const size_t chunkSize = bounds.getWidth() * chunkHeight * Color::getBytesPerModel(display->getColorModel());

		auto chunkPtr = pixelData.data();
		int32_t chunkY = bounds.getY();

		// Writing chunks [0; last - 1], since last one can be partial with its own size
		if (chunkCount > 1) {
			const auto chunkCountExceptLast = chunkCount - 1;

			for (size_t chunkIndex = 0; chunkIndex < chunkCountExceptLast; chunkIndex++) {
				chunkWriter(
					chunkIndex,
					chunkCount,
					Rectangle(0, chunkY, bounds.getWidth(), chunkHeight),
					{ chunkPtr, chunkSize },
					arg
				);

				chunkY += chunkHeight;
				chunkPtr += chunkSize;
			}
		}

		// Writing last chunk
		const auto pixelDataEndPtr = pixelData.data() + pixelData.size() - 1;

		if (chunkPtr <= pixelDataEndPtr) {
			// ESP_LOGI("YOBA", "chunkY: %d, chunkPtr: %p, pixelDataEndPtr: %p, pizda diff: %d", chunkY, chunkPtr, pixelDataEndPtr, (pixelDataEndPtr - chunkPtr));

			chunkWriter(
				chunkCount - 1,
				chunkCount,
				Rectangle(0, chunkY, bounds.getWidth(), bounds.getHeight() - chunkY),
				{ chunkPtr, static_cast<size_t>(pixelDataEndPtr - chunkPtr + 1) },
				arg
			);
		}
	}
}

#endif
