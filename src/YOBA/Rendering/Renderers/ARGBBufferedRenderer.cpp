#include <cstring>

#include <YOBA/Rendering/Renderers/ARGBBufferedRenderer.hpp>
#include <YOBA/Core/Colors.hpp>

namespace YOBA {
	void ARGBBufferedRenderer::flush() {
		_target->flush(
			Rectangle(getTarget()->getSize()),
			{ getCurrentFrameBuffer(), _frameBufferLength }
		);
	}

	void ARGBBufferedRenderer::setPixel(const Point& position, const Color* color) {
		setPixelClipped(
			this,
			position,
			color,
			[](ARGBBufferedRenderer* renderer, const Point& position, const Color* color) {
				renderer->setPixelUnsafe(position, color);
			}
		);
	}

	void ARGBBufferedRenderer::computeFrameBufferLength() {
		_frameBufferLength = getTarget()->getSize().getSquare() * 3;
	}

	void ARGBBufferedRenderer::clear(const Color* color) {
		const auto color8 = reinterpret_cast<const ARGBColor*>(color);
		const auto frameBufferPtr = getCurrentFrameBuffer();

		// 1st pixel
		frameBufferPtr[0] = color8->getR();
		frameBufferPtr[1] = color8->getG();
		frameBufferPtr[2] = color8->getB();

		// Copying 1st pixel up to end of pixel buffer
		size_t copiedBytes = 3;

		while (copiedBytes * 2 <= _frameBufferLength) {
			std::memcpy(frameBufferPtr + copiedBytes, frameBufferPtr, copiedBytes);
			copiedBytes *= 2;
		}

		// Copying remaining part
		if (copiedBytes < _frameBufferLength)
			std::memcpy(frameBufferPtr + copiedBytes, frameBufferPtr, _frameBufferLength - copiedBytes);
	}

	void ARGBBufferedRenderer::setPixelUnsafe(const Point& point, const Color* color) const {
		const auto frameBufferPtr = getCurrentFrameBuffer() + getPixelIndex(point) * 3;
		const auto argbColor = reinterpret_cast<const ARGBColor*>(color);

		if (argbColor->getA() == 0xFF) {
			frameBufferPtr[0] = argbColor->getR();
			frameBufferPtr[1] = argbColor->getG();
			frameBufferPtr[2] = argbColor->getB();
		}
		else {
			RGB888Color::blend(
				frameBufferPtr[0],
				frameBufferPtr[1],
				frameBufferPtr[2],

				argbColor->getA(),
				argbColor->getR(),
				argbColor->getG(),
				argbColor->getB()
			);
		}
	}

	void ARGBBufferedRenderer::strokeHorizontalLine(const Point& position, const uint16_t length, const Color* color) {
		strokeHorizontalLineClipped(
			this,
			position,
			length,
			color,
			[](ARGBBufferedRenderer* renderer, const Point& position, uint16_t length, const Color* color) {
				const auto argbColor = reinterpret_cast<const ARGBColor*>(color);
				auto frameBufferPtr = renderer->getCurrentFrameBuffer() + renderer->getPixelIndex(position.getX(), position.getY()) * 3;

				if (argbColor->getA() == 0xFF) {
					// 1st pixel
					frameBufferPtr[0] = argbColor->getR();
					frameBufferPtr[1] = argbColor->getG();
					frameBufferPtr[2] = argbColor->getB();

					// Copying 1st pixel up to end of 1st row
					const size_t lengthBytes = length * 3;

					size_t copiedBytes = 3;

					while (copiedBytes * 2 <= lengthBytes) {
						std::memcpy(frameBufferPtr + copiedBytes, frameBufferPtr, copiedBytes);
						copiedBytes *= 2;
					}

					// Copying remaining part
					if (copiedBytes < lengthBytes)
						std::memcpy(frameBufferPtr + copiedBytes, frameBufferPtr, lengthBytes - copiedBytes);
				}
				else {
					for (size_t x = 0; x < length; ++x) {
						RGB888Color::blend(
							frameBufferPtr[0],
							frameBufferPtr[1],
							frameBufferPtr[2],

							argbColor->getA(),
							argbColor->getR(),
							argbColor->getG(),
							argbColor->getB()
						);

						frameBufferPtr += 3;
					}
				}
			}
		);
	}

	void ARGBBufferedRenderer::strokeVerticalLine(const Point& position, const uint16_t length, const Color* color) {
		strokeVerticalLineClipped(
			this,
			position,
			length,
			color,
			[](ARGBBufferedRenderer* renderer, const Point& position, uint16_t length, const Color* color) {
				auto frameBufferPtr = renderer->getCurrentFrameBuffer() + renderer->getPixelIndex(position) * 3;
				const uint16_t scanlineLength = (renderer->_target->getSize().getWidth() - 1) * 3;
				const auto argbColor = reinterpret_cast<const ARGBColor*>(color);

				if (argbColor->getA() == 0xFF) {
					for (size_t i = 0; i < length; i++) {
						frameBufferPtr[0] = argbColor->getR();
						frameBufferPtr[1] = argbColor->getG();
						frameBufferPtr[2] = argbColor->getB();

						frameBufferPtr += 3 + scanlineLength;
					}
				}
				else {
					for (size_t i = 0; i < length; i++) {
						RGB888Color::blend(
							frameBufferPtr[0],
							frameBufferPtr[1],
							frameBufferPtr[2],

							argbColor->getA(),
							argbColor->getR(),
							argbColor->getG(),
							argbColor->getB()
						);

						frameBufferPtr += 3 + scanlineLength;
					}
				}
			}
		);
	}

	void ARGBBufferedRenderer::fillRectangle(const Rectangle& bounds, const Color* color) {
		fillRectangleClipped(
			this,
			bounds,
			color,
			[](ARGBBufferedRenderer* renderer, const Rectangle& bounds, const Color* color) {
				auto frameBufferPtr = renderer->getCurrentFrameBuffer() + renderer->getPixelIndex(bounds.getX(), bounds.getY()) * 3;
				const auto argbColor = reinterpret_cast<const ARGBColor*>(color);

				if (argbColor->getA() == 0xFF) {
					// 1st pixel
					frameBufferPtr[0] = argbColor->getR();
					frameBufferPtr[1] = argbColor->getG();
					frameBufferPtr[2] = argbColor->getB();

					// Copying 1st pixel up to end of 1st row
					const size_t boundsWidthBytes = bounds.getWidth() * 3;

					size_t copiedBytes = 3;

					while (copiedBytes * 2 <= boundsWidthBytes) {
						std::memcpy(frameBufferPtr + copiedBytes, frameBufferPtr, copiedBytes);
						copiedBytes *= 2;
					}

					// Copying remaining part of 1st row
					if (copiedBytes < boundsWidthBytes)
						std::memcpy(frameBufferPtr + copiedBytes, frameBufferPtr, boundsWidthBytes - copiedBytes);

					// Copying 1st row down to end of rectangle
					const size_t scanlineLength = renderer->_target->getSize().getWidth() * 3;

					for (size_t y = 1; y < bounds.getHeight(); ++y)
						std::memcpy(frameBufferPtr + y * scanlineLength, frameBufferPtr, boundsWidthBytes);
				}
				else {
					const auto scanlineLength = (renderer->_target->getSize().getWidth() - bounds.getWidth()) * 3;

					for (size_t y = 0; y < bounds.getHeight(); y++) {
						for (size_t x = 0; x < bounds.getWidth(); x++) {
							RGB888Color::blend(
								frameBufferPtr[0],
								frameBufferPtr[1],
								frameBufferPtr[2],

								argbColor->getA(),
								argbColor->getR(),
								argbColor->getG(),
								argbColor->getB()
							);

							frameBufferPtr += 3;
						}

						frameBufferPtr += scanlineLength;
					}
				}
			}
		);
	}

	void ARGBBufferedRenderer::putImage(const Rectangle& bounds, const Image* image) {
		const auto embeddedImage = reinterpret_cast<const EmbeddedImage*>(image);

		if (
			embeddedImage->getColorModel() != ColorModel::ARGB
			|| !_clip.intersects(bounds)
		)
			return;

		auto x = bounds.getX();
		auto y = bounds.getY();

		const auto imageWidth = image->getSize().getWidth();
		const auto imageHeight = image->getSize().getHeight();
		uint16_t imageY;
		uint16_t imageX;

		const auto clipX1 = _clip.getX();
		const auto clipY1 = _clip.getY();
		const auto clipX2 = _clip.getX2();
		const auto clipY2 = _clip.getY2();

		auto frameBufferPtr = getCurrentFrameBuffer() + getPixelIndex(x, y) * 3;
		const auto frameBufferLineStep = (getTarget()->getSize().getWidth() - imageWidth) * 3;

		auto bitmapPtr = embeddedImage->getBitmap();

		// With alpha
		if (embeddedImage->getOptions() & EmbeddedImageOptions::alpha8Bit) {
			uint8_t bitmapBitIndex = 0;

			bool containsY;
			bool containsYX;

			uint8_t alpha;
			uint32_t value24Bit;
			uint8_t* value24BitPtr;

			for (imageY = 0; imageY < imageHeight; imageY++) {
				containsY = y >= clipY1 && y <= clipY2;

				for (imageX = 0; imageX < imageWidth; imageX++) {
					containsYX = containsY && x >= clipX1 && x <= clipX2;

					// 0x00 => alpha < 0xFF
					if (*bitmapPtr & (1 << bitmapBitIndex)) {
						bitmapBitIndex++;

						if (bitmapBitIndex > 7) {
							bitmapBitIndex = 0;
							bitmapPtr++;
						}

						// Decoding alpha value
						alpha = *reinterpret_cast<const uint16_t*>(bitmapPtr) >> bitmapBitIndex;
						bitmapPtr++;

						if (containsYX) {
							value24Bit = *reinterpret_cast<const uint32_t*>(bitmapPtr) >> bitmapBitIndex;

							// )))
							if (alpha == 0xFF) {
								std::memcpy(frameBufferPtr, &value24Bit, 3);
							}
							// (((
							else {
								value24BitPtr = reinterpret_cast<uint8_t*>(&value24Bit);

								RGB888Color::blend(
									frameBufferPtr[0],
									frameBufferPtr[1],
									frameBufferPtr[2],

									alpha,
									value24BitPtr[0],
									value24BitPtr[1],
									value24BitPtr[2]
								);
							}
						}

						bitmapPtr += 3;
					}
					// alpha == 0xFF
					// Pixel can be safely skipped
					else {
						bitmapBitIndex++;

						if (bitmapBitIndex > 7) {
							bitmapBitIndex = 0;
							bitmapPtr++;
						}
					}

					x++;

					frameBufferPtr += 3;
				}

				x = bounds.getX();
				y++;

				frameBufferPtr += frameBufferLineStep;
			}
		}
		// Without
		else {
			for (imageY = 0; imageY < imageHeight; imageY++) {
				// Contains Y
				if (y >= clipY1 && y <= clipY2) {
					for (imageX = 0; imageX < imageWidth; imageX++) {
						// Contains X
						if (x >= clipX1 && x <= clipX2)
							std::memcpy(frameBufferPtr, bitmapPtr, 3);

						x++;

						frameBufferPtr += 3;
						bitmapPtr += 3;
					}

					x = bounds.getX();
				}
				// Skipping image line
				else {
					frameBufferPtr += imageWidth * 3;
					bitmapPtr += imageWidth * 3;
				}

				y++;

				frameBufferPtr += frameBufferLineStep;
			}
		}
	}
}
