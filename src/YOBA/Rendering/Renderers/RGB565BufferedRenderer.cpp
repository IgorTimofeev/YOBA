#include <cstring>

#include <YOBA/Rendering/Renderers/RGB565BufferedRenderer.hpp>
#include <YOBA/Core/Rectangle.hpp>

namespace YOBA {
	void RGB565BufferedRenderer::computeFrameBufferLength() {
		_frameBufferLength = _target->getSize().getSquare() * 2;
	}

	void RGB565BufferedRenderer::flush() {
		_target->flush(
			Rectangle(_target->getSize()),
			{ _frameBuffer, _frameBufferLength }
		);
	}

	void RGB565BufferedRenderer::setPixelUnsafe(const Point& position, const Color* color) const {
		*(reinterpret_cast<uint16_t*>(_frameBuffer) + getPixelIndex(position))
			= static_cast<const RGB565Color*>(color)->getValue();
	}

	void RGB565BufferedRenderer::setPixel(const Point& position, const Color* color) {
		setPixelClipped(
			this,
			position,
			color,
			[](RGB565BufferedRenderer* renderer, const Point& position, const Color* color) {
				renderer->setPixelUnsafe(position, color);
			}
		);
	}

	void RGB565BufferedRenderer::strokeHorizontalLine(const Point& position, const uint16_t length, const Color* color) {
		strokeHorizontalLineClipped(
			this,
			position,
			length,
			color,
			[](RGB565BufferedRenderer* renderer, const Point& position, uint16_t length, const Color* color) {
				std::fill_n(
					reinterpret_cast<uint16_t*>(renderer->_frameBuffer) + renderer->getPixelIndex(position),
					length,
					static_cast<const RGB565Color*>(color)->getValue()
				);
			}
		);
	}

	void RGB565BufferedRenderer::strokeVerticalLine(const Point& position, const uint16_t length, const Color* color) {
		strokeVerticalLineClipped(
			this,
			position,
			length,
			color,
			[](RGB565BufferedRenderer* renderer, const Point& position, uint16_t length, const Color* color) {
				auto frameBufferPtr = reinterpret_cast<uint16_t*>(renderer->_frameBuffer) + renderer->getPixelIndex(position);
				const uint16_t scanlineLength = renderer->_target->getSize().getWidth();
				const auto colorValue = static_cast<const RGB565Color*>(color)->getValue();

				for (uint16_t i = 0; i < length; i++) {
					*frameBufferPtr = colorValue;
					frameBufferPtr += scanlineLength;
				}
			}
		);
	}

	void RGB565BufferedRenderer::fillRectangle(const Rectangle& bounds, const Color* color) {
		fillRectangleClipped(
			this,
			bounds,
			color,
			[](RGB565BufferedRenderer* renderer, const Rectangle& bounds, const Color* color) {
				auto frameBufferPtr = reinterpret_cast<uint16_t*>(renderer->_frameBuffer) + renderer->getPixelIndex(bounds.getX(), bounds.getY());
				const uint16_t scanlineLength = renderer->_target->getSize().getWidth();
				const auto colorValue = static_cast<const RGB565Color*>(color)->getValue();

				for (uint16_t i = 0; i < bounds.getHeight(); i++) {
					std::fill_n(frameBufferPtr, bounds.getWidth(), colorValue);
					frameBufferPtr += scanlineLength;
				}
			}
		);
	}

	void RGB565BufferedRenderer::clear(const Color* color) {
		std::fill_n(
			reinterpret_cast<uint16_t*>(_frameBuffer),
			getFrameBufferLength() / 2,
			static_cast<const RGB565Color*>(color)->getValue()
		);
	}

	void RGB565BufferedRenderer::putImage(const Rectangle& bounds, const Image* image) {
		const auto embeddedImage = reinterpret_cast<const EmbeddedImage*>(image);

		if (
			embeddedImage->getColorModel() != ColorModel::RGB565
			|| !_clip.intersects(bounds)
		)
			return;

		auto x = bounds.getX();
		auto y = bounds.getY();

		const auto clipX1 = _clip.getX();
		const auto clipY1 = _clip.getY();
		const auto clipX2 = _clip.getX2();
		const auto clipY2 = _clip.getY2();

		const auto imageWidth = image->getSize().getWidth();
		const auto imageHeight = image->getSize().getHeight();
		uint16_t imageY;
		uint16_t imageX;

		auto frameBufferPtr = reinterpret_cast<uint16_t*>(_frameBuffer) + getPixelIndex(x, y);
		const size_t frameBufferLineStep = _target->getSize().getWidth() - imageWidth;

		// With alpha
		if (embeddedImage->getOptions() & EmbeddedImageOptions::alpha1Bit) {
			bool containsY;
			bool containsYX;

			auto bitmapPtr = embeddedImage->getBitmap();
			uint8_t bitmapBitIndex = 0;

			// 0000 0000 | 0000 0000 | 0000 0000 | 0000 0000
			// ---- ---- | ---- -+-- | ---- ---- | ---- -2--
			for (imageY = 0; imageY < imageHeight; imageY++) {
				containsY = y >= clipY1 && y <= clipY2;

				for (imageX = 0; imageX < imageWidth; imageX++) {
					containsYX = containsY && x >= clipX1 && x <= clipX2;

					// Non-transparent
					if (*bitmapPtr & (1 << bitmapBitIndex)) {
						bitmapBitIndex++;

						// Easy
						if (bitmapBitIndex > 7) {
							bitmapBitIndex = 0;
							bitmapPtr++;

							if (containsYX)
								*frameBufferPtr = *reinterpret_cast<const uint16_t*>(bitmapPtr);
						}
						// Dark souls
						else {
							if (containsYX)
								*frameBufferPtr = static_cast<uint16_t>((*reinterpret_cast<const uint32_t*>(bitmapPtr) >> bitmapBitIndex) & 0xFFFF);
						}

						bitmapPtr += 2;
					}
					// Transparent
					else {
						bitmapBitIndex++;

						if (bitmapBitIndex > 7) {
							bitmapBitIndex = 0;
							bitmapPtr++;
						}
					}

					x++;
					frameBufferPtr++;
				}

				x = bounds.getX();
				y++;

				frameBufferPtr += frameBufferLineStep;
			}
		}
		// Without
		else {
			auto bitmapPtr = reinterpret_cast<const uint16_t*>(embeddedImage->getBitmap());

			for (imageY = 0; imageY < imageHeight; imageY++) {
				// Contains Y
				if (y >= clipY1 && y <= clipY2) {
					for (imageX = 0; imageX < imageWidth; imageX++) {
						// Contains X
						if (x >= clipX1 && x <= clipX2)
							*frameBufferPtr = *bitmapPtr;

						x++;

						frameBufferPtr++;
						bitmapPtr++;
					}

					x = bounds.getX();
				}
				// Skipping image line
				else {
					frameBufferPtr += imageWidth;
					bitmapPtr += imageWidth;
				}

				y++;
				frameBufferPtr += frameBufferLineStep;
			}
		}
	}
}