#include <YOBA/Rendering/Renderers/Indexed8Renderer.hpp>
#include <YOBA/Core/Rectangle.hpp>

namespace YOBA {
	Indexed8Renderer::Indexed8Renderer(const uint8_t paletteLength) : IndexedRenderer(paletteLength) {

	}

	void Indexed8Renderer::setPixel(const Point& position, const Color* color) {
		setPixelClipped(
			this,
			position,
			color,
			[](Indexed8Renderer* renderer, const Point& position, const Color* color) {
				renderer->setPixelUnsafe(position, color);
			}
		);
	}

	void Indexed8Renderer::computePaletteIndicesBufferLength() {
		_paletteIndicesBufferLength = _target->getSize().getSquare();
	}

	void Indexed8Renderer::flush() {
		switch (_target->getColorModel()) {
			case ColorModel::RGB565: {
				const auto& size = _target->getSize();

				const auto frameBufferPtr = getCurrentFrameBuffer();
				const uint16_t* chunkEndPtr = reinterpret_cast<uint16_t*>(frameBufferPtr + _frameBufferLength);

				const uint16_t* palettePtr = reinterpret_cast<uint16_t*>(getPalette());
				const uint8_t* paletteIndicesBufferPtr = _paletteIndicesBuffer;

				for (uint16_t y = 0; y < size.getHeight(); y += _frameBufferHeight) {
					auto chunkPtr = reinterpret_cast<uint16_t*>(frameBufferPtr);

					// Taking indices from palette, converting them to color & copying to pixel buffer
					while (chunkPtr < chunkEndPtr) {
						*chunkPtr = palettePtr[*paletteIndicesBufferPtr];
						chunkPtr++;
						paletteIndicesBufferPtr++;
					}

					// Writing pixel buffer on target
					_target->flush(
						Rectangle(0, y, size.getWidth(), _frameBufferHeight),
						{ frameBufferPtr, _frameBufferLength }
					);
				}

				break;
			}
			// TODO: move this to some sort of RGB666Bit8PaletteRenderer
			case ColorModel::RGB666: {
				const auto& size = _target->getSize();

				const auto frameBufferPtr = getCurrentFrameBuffer();
				const uint8_t* chunkEndPtr = frameBufferPtr + _frameBufferLength;
				const uint8_t* paletteIndicesBufferPtr = _paletteIndicesBuffer;

				for (uint16_t y = 0; y < size.getHeight(); y += _frameBufferHeight) {
					auto chunkPtr = frameBufferPtr;

					// Taking indices from palette, converting them to color & copying to pixel buffer
					while (chunkPtr < chunkEndPtr) {
						std::memcpy(chunkPtr, getPalette() + *paletteIndicesBufferPtr, 3);
						paletteIndicesBufferPtr++;
						chunkPtr += 3;
					}

					// Writing pixel buffer on target
					_target->flush(
						Rectangle(0, y, size.getWidth(), _frameBufferHeight),
						{ frameBufferPtr, _frameBufferLength }
					);
				}

				break;
			}
			default:
				break;
		}
	}

	void Indexed8Renderer::setPixelUnsafe(const Point& point, const Color* color) {
		_paletteIndicesBuffer[getPixelIndex(point)] = getPaletteIndex(color);
	}

	void Indexed8Renderer::clear(const Color* color) {
		std::memset(_paletteIndicesBuffer, getPaletteIndex(color), _paletteIndicesBufferLength);
	}

	void Indexed8Renderer::strokeHorizontalLine(const Point& position, const uint16_t length, const Color* color) {
		strokeHorizontalLineClipped(
			this,
			position,
			length,
			color,
			[](Indexed8Renderer* renderer, const Point& position, uint16_t length, const Color* color) {
				std::memset(
					renderer->_paletteIndicesBuffer + renderer->getPixelIndex(position),
					renderer->getPaletteIndex(color),
					length
				);
			}
		);
	}

	void Indexed8Renderer::strokeVerticalLine(const Point& position, const uint16_t length, const Color* color) {
		strokeVerticalLineClipped(
			this,
			position,
			length,
			color,
			[](Indexed8Renderer* renderer, const Point& position, uint16_t length, const Color* color) {
				uint8_t* paletteIndicesBufferPtr = renderer->_paletteIndicesBuffer + renderer->getPixelIndex(position);
				const uint16_t scanlineLength = renderer->_target->getSize().getWidth();
				const auto paletteIndex = renderer->getPaletteIndex(color);

				for (uint16_t i = 0; i < length; i++) {
					*paletteIndicesBufferPtr = paletteIndex;
					paletteIndicesBufferPtr += scanlineLength;
				}
			}
		);
	}

	void Indexed8Renderer::fillRectangle(const Rectangle& bounds, const Color* color) {
		fillRectangleClipped(
			this,
			bounds,
			color,
			[](Indexed8Renderer* renderer, const Rectangle& bounds, const Color* color) {
				uint8_t* paletteIndicesBufferPtr = renderer->_paletteIndicesBuffer + renderer->getPixelIndex(bounds.getPosition());
				const uint16_t scanlineLength = renderer->_target->getSize().getWidth();
				const auto paletteIndex = renderer->getPaletteIndex(color);

				for (uint16_t i = 0; i < bounds.getHeight(); i++) {
					std::memset(paletteIndicesBufferPtr, paletteIndex, bounds.getWidth());
					paletteIndicesBufferPtr += scanlineLength;
				}
			}
		);
	}

	void Indexed8Renderer::putImage(const Rectangle& bounds, const Image* image) {
		const auto embeddedImage = reinterpret_cast<const EmbeddedImage*>(image);

		if (embeddedImage->getColorModel() != ColorModel::indexed8)
			return;

		auto paletteIndicesBufferPtr = _paletteIndicesBuffer + getPixelIndex(bounds.getPosition());
		auto bitmapPtr = embeddedImage->getBitmap();

		const auto scanlineLength = _target->getSize().getWidth() - image->getSize().getWidth();

		// With alpha
		if (embeddedImage->getOptions() & EmbeddedImageOptions::alpha1Bit) {
			uint8_t bitmapBitIndex = 0;

			// 0000 0000|0000 0000
			// ---- -+--|---- -2--
			for (uint16_t y = 0; y < image->getSize().getHeight(); y++) {
				for (uint16_t x = 0; x < image->getSize().getWidth(); x++) {
					// Non-transparent
					if (*bitmapPtr & 1 << bitmapBitIndex) {
						bitmapBitIndex++;

						// Easy
						if (bitmapBitIndex > 7) {
							bitmapBitIndex = 0;
							bitmapPtr++;

							*paletteIndicesBufferPtr = *bitmapPtr;

							paletteIndicesBufferPtr++;
							bitmapPtr++;
						}
						// Dark souls
						else {
							*paletteIndicesBufferPtr = static_cast<uint8_t>(*reinterpret_cast<const uint16_t*>(bitmapPtr) >> bitmapBitIndex & 0xFF);

							paletteIndicesBufferPtr++;
							bitmapPtr++;
						}
					}
					// Transparent
					else {
						bitmapBitIndex++;

						if (bitmapBitIndex > 7) {
							bitmapBitIndex = 0;
							bitmapPtr++;
						}

						paletteIndicesBufferPtr++;
					}
				}

				paletteIndicesBufferPtr += scanlineLength;
			}
		}
		// Without
		else {
			for (uint16_t y = 0; y < image->getSize().getHeight(); y++) {
				for (uint16_t x = 0; x < image->getSize().getWidth(); x++) {
					*paletteIndicesBufferPtr = *bitmapPtr;

					paletteIndicesBufferPtr++;
					bitmapPtr++;
				}

				paletteIndicesBufferPtr += scanlineLength;
			}
		}
	}

	void Indexed8Renderer::setOpenComputersPaletteColors() {
		constexpr uint8_t reds = 6;
		constexpr uint8_t greens = 8;
		constexpr uint8_t blues = 5;

		for (uint8_t index = 0; index < 240; index++) {
			const uint8_t idxB = index % blues;
			const uint8_t idxG = index / blues % greens;
			const uint8_t idxR = index / blues / greens % reds;

			const auto r = static_cast<uint8_t>(std::round(static_cast<float>(idxR) * 255.0f / (static_cast<float>(reds) - 1.0f)));
			const auto g = static_cast<uint8_t>(std::round(static_cast<float>(idxG) * 255.0f / (static_cast<float>(greens) - 1.0f)));
			const auto b = static_cast<uint8_t>(std::round(static_cast<float>(idxB) * 255.0f / (static_cast<float>(blues) - 1.0f)));

			setPaletteColor(index, RGB888Color(r, g, b));
		}

		for (uint8_t index = 0; index < 16; index++) {
			const auto shade = static_cast<uint8_t>(std::round(255.0f * static_cast<float>(index + 1) / 16.0f));

			setPaletteColor(240 + index, RGB888Color(shade, shade, shade));
		}
	}
}