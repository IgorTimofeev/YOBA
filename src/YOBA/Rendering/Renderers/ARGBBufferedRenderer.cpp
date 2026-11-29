#include <cstring>

#include <YOBA/Rendering/Renderers/ARGBBufferedRenderer.hpp>
#include <YOBA/Core/Colors.hpp>

namespace YOBA {
	void ARGBBufferedRenderer::flush() {
		_target->writePixels(
			Rectangle(getTarget()->getSize()),
			{ _frameBuffer, _frameBufferLength }
		);
	}

	size_t ARGBBufferedRenderer::computeFrameBufferLength() const {
		return getTarget()->getSize().getSquare() * 3;
	}

	void ARGBBufferedRenderer::clearNative(const Color* color) {
		const auto color8 = reinterpret_cast<const ARGBColor*>(color);

		// 1st pixel
		_frameBuffer[0] = color8->getR();
		_frameBuffer[1] = color8->getG();
		_frameBuffer[2] = color8->getB();

		// Copying 1st pixel up to end of pixel buffer
		size_t copiedBytes = 3;

		while (copiedBytes * 2 <= _frameBufferLength) {
			std::memcpy(_frameBuffer + copiedBytes, _frameBuffer, copiedBytes);
			copiedBytes *= 2;
		}

		// Copying remaining part
		if (copiedBytes < _frameBufferLength)
			std::memcpy(_frameBuffer + copiedBytes, _frameBuffer, _frameBufferLength - copiedBytes);
	}

	void ARGBBufferedRenderer::setPixelNative(const Point& point, const Color* color) {
		const auto frameBufferPtr = _frameBuffer + getPixelIndex(point) * 3;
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

	void ARGBBufferedRenderer::strokeHorizontalLineNative(const Point& point, const uint16_t length, const Color* color) {
		const auto argbColor = reinterpret_cast<const ARGBColor*>(color);
		auto frameBufferPtr = _frameBuffer + getPixelIndex(point.getX(), point.getY()) * 3;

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

	void ARGBBufferedRenderer::strokeVerticalLineNative(const Point& point, const uint16_t length, const Color* color) {
		auto frameBufferPtr = _frameBuffer + getPixelIndex(point) * 3;
		const uint16_t scanlineLength = (_target->getSize().getWidth() - 1) * 3;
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

	void ARGBBufferedRenderer::fillRectangleNative(const Rectangle& bounds, const Color* color) {
		auto frameBufferPtr = _frameBuffer + getPixelIndex(bounds.getX(), bounds.getY()) * 3;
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
			const size_t scanlineWidth = getTarget()->getSize().getWidth() * 3;

			for (size_t y = 1; y < bounds.getHeight(); ++y)
				std::memcpy(frameBufferPtr + y * scanlineWidth, frameBufferPtr, boundsWidthBytes);
		}
		else {
			const auto scanlineLength = (_target->getSize().getWidth() - bounds.getWidth()) * 3;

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

	void ARGBBufferedRenderer::putImageNative(const Rectangle& bounds, const Image* image) {
		const auto embeddedImage = reinterpret_cast<const EmbeddedImage*>(image);

		if (embeddedImage->getColorModel() != ColorModel::ARGB)
			return;

		auto x = bounds.getX();
		auto y = bounds.getY();

		uint16_t imageY;
		uint16_t imageX;

		bool containsY;

		const auto& clip = getClip();
		const auto clipX1 = clip.getX();
		const auto clipY1 = clip.getY();
		const auto clipX2 = clip.getX2();
		const auto clipY2 = clip.getY2();

		auto frameBufferPtr = _frameBuffer + getPixelIndex(x, y) * 3;
		const auto frameBufferScanlineLength = (getTarget()->getSize().getWidth() - image->getSize().getWidth()) * 3;

		auto bitmapPtr = embeddedImage->getBitmap();

		// With alpha
		if (embeddedImage->getOptions() & EmbeddedImageOptions::alpha8Bit) {
			uint8_t bitmapBitIndex = 0;
			bool containsYX;
			uint8_t alpha;
			uint32_t value24Bit;
			uint8_t* value24BitPtr;

			for (imageY = 0; imageY < image->getSize().getHeight(); imageY++) {
				containsY = y >= clipY1 && y <= clipY2;

				for (imageX = 0; imageX < image->getSize().getWidth(); imageX++) {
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

				frameBufferPtr += frameBufferScanlineLength;
			}
		}
		// Without
		else {
			for (imageY = 0; imageY < image->getSize().getHeight(); imageY++) {
				containsY = y >= clipY1 && y <= clipY2;

				for (imageX = 0; imageX < image->getSize().getWidth(); imageX++) {
					if (containsY && x >= clipX1 && x <= clipX2)
						std::memcpy(frameBufferPtr, bitmapPtr, 3);

					x++;

					frameBufferPtr += 3;
					bitmapPtr += 3;
				}

				x = bounds.getX();
				y++;

				frameBufferPtr += frameBufferScanlineLength;
			}
		}
	}
}
