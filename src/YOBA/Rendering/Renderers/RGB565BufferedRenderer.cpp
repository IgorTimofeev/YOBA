#include <cstring>

#include <YOBA/Rendering/Renderers/RGB565BufferedRenderer.hpp>
#include <YOBA/Core/Rectangle.hpp>

namespace YOBA {
	size_t RGB565BufferedRenderer::computeFrameBufferLength() const {
		return _target->getSize().getSquare() * 2;
	}

	void RGB565BufferedRenderer::flush() {
		// Waiting for all async writing to complete (it not yet)
		_target->waitForPixelWriting();

		// Flushing frame buffer chunk-by-chunk onto target
		const auto& size = _target->getSize();

		auto chunkPtr = _frameBuffer;
		const size_t chunkLength = size.getWidth() * _flushingChunkHeight * 2;

		for (uint16_t y = 0; y < size.getHeight(); y += _flushingChunkHeight) {
			_target->writePixels(
				Rectangle(0, y, size.getWidth(), _flushingChunkHeight),
				{ chunkPtr, chunkLength }
			);

			chunkPtr += chunkLength;
		}

		// Next writing will be on
		swapFrameBuffers();
	}

	void RGB565BufferedRenderer::clearNative(const Color* color) {
		std::fill_n(
			reinterpret_cast<uint16_t*>(_frameBuffer),
			getFrameBufferLength() / 2,
			static_cast<const RGB565Color*>(color)->getValue()
		);
	}

	void RGB565BufferedRenderer::setPixelNative(const Point& point, const Color* color) {
		*(reinterpret_cast<uint16_t*>(_frameBuffer) + getPixelIndex(point))
			= static_cast<const RGB565Color*>(color)->getValue();
	}

	void RGB565BufferedRenderer::strokeHorizontalLineNative(const Point& point, const uint16_t length, const Color* color) {
		std::fill_n(
			reinterpret_cast<uint16_t*>(_frameBuffer) + getPixelIndex(point),
			length,
			static_cast<const RGB565Color*>(color)->getValue()
		);
	}

	void RGB565BufferedRenderer::strokeVerticalLineNative(const Point& point, const uint16_t length, const Color* color) {
		auto frameBufferPtr = reinterpret_cast<uint16_t*>(_frameBuffer) + getPixelIndex(point);
		const uint16_t scanlineLength = _target->getSize().getWidth();
		const auto value = static_cast<const RGB565Color*>(color)->getValue();

		for (uint16_t i = 0; i < length; i++) {
			*frameBufferPtr = value;
			frameBufferPtr += scanlineLength;
		}
	}

	void RGB565BufferedRenderer::fillRectangleNative(const Rectangle& bounds, const Color* color) {
		auto frameBufferPtr = reinterpret_cast<uint16_t*>(_frameBuffer) + getPixelIndex(bounds.getX(), bounds.getY());
		const uint16_t scanlineLength = _target->getSize().getWidth();
		const auto value = static_cast<const RGB565Color*>(color)->getValue();

		for (uint16_t i = 0; i < bounds.getHeight(); i++) {
			std::fill_n(frameBufferPtr, bounds.getWidth(), value);
			frameBufferPtr += scanlineLength;
		}
	}

	void RGB565BufferedRenderer::putImageNative(const Rectangle& bounds, const Image* image) {
		const auto embeddedImage = reinterpret_cast<const EmbeddedImage*>(image);

		if (embeddedImage->getColorModel() != ColorModel::RGB565)
			return;

		auto frameBufferPtr = reinterpret_cast<uint16_t*>(_frameBuffer) + getPixelIndex(bounds.getPosition());
		const size_t frameBufferScanlineLength = _target->getSize().getWidth() - image->getSize().getWidth();

		// With alpha
		if (embeddedImage->getOptions() & EmbeddedImageOptions::alpha1Bit) {
			auto bitmapPtr = embeddedImage->getBitmap();

			uint8_t bitmapBitIndex = 0;

			// 0000 0000 | 0000 0000 | 0000 0000 | 0000 0000
			// ---- ---- | ---- -+-- | ---- ---- | ---- -2--
			for (uint16_t y = 0; y < image->getSize().getHeight(); y++) {
				for (uint16_t x = 0; x < image->getSize().getWidth(); x++) {
					// Non-transparent
					if (*bitmapPtr & (1 << bitmapBitIndex)) {
						bitmapBitIndex++;

						// Easy
						if (bitmapBitIndex > 7) {
							bitmapBitIndex = 0;
							bitmapPtr++;

							*frameBufferPtr = *reinterpret_cast<const uint16_t*>(bitmapPtr);
							frameBufferPtr++;
							bitmapPtr += 2;
						}
						// Dark souls
						else {
							*frameBufferPtr = static_cast<uint16_t>((*reinterpret_cast<const uint32_t*>(bitmapPtr) >> bitmapBitIndex) & 0xFFFF);

							frameBufferPtr++;
							bitmapPtr += 2;
						}
					}
					// Transparent
					else {
						bitmapBitIndex++;

						if (bitmapBitIndex > 7) {
							bitmapBitIndex = 0;
							bitmapPtr++;
						}

						frameBufferPtr++;
					}
				}

				frameBufferPtr += frameBufferScanlineLength;
			}
		}
		// Without
		else {
			auto bitmapPtr = reinterpret_cast<const uint16_t*>(embeddedImage->getBitmap());

			for (uint16_t y = 0; y < image->getSize().getHeight(); y++) {
				for (uint16_t x = 0; x < image->getSize().getWidth(); x++) {
					*frameBufferPtr = *bitmapPtr;

					frameBufferPtr++;
					bitmapPtr++;
				}

				frameBufferPtr += frameBufferScanlineLength;
			}
		}
	}
}