#include <YOBA/Rendering/Renderers/BufferedRenderer.hpp>
#include <YOBA/System.hpp>

namespace YOBA {
	void BufferedRenderer::setup(
		const bool usePSRAM,
		const bool useDoubleBuffering
	) {
		_usePSRAM = usePSRAM;
		_useDoubleBuffering = useDoubleBuffering;
	}

	uint8_t BufferedRenderer::getFrameBufferCount() const {
		return _frameBufferCount;
	}

	uint8_t** BufferedRenderer::getFrameBuffers() {
		return _frameBuffers;
	}

	void BufferedRenderer::reallocateFrameBuffers() {
		if (_useDoubleBuffering) {
			_frameBufferCount = 2;

			Memory::reallocate(
				_frameBuffers[0],
				_frameBufferLength,
				_usePSRAM
			);

			Memory::reallocate(
				_frameBuffers[1],
				_frameBufferLength,
				_usePSRAM
			);
		}
		else {
			_frameBufferCount = 1;

			Memory::reallocate(
				_frameBuffers[0],
				_frameBufferLength,
				_usePSRAM
			);

			_frameBuffers[1] = nullptr;
		}

		_frameBuffer = _frameBuffers[0];
	}

	void BufferedRenderer::swapFrameBuffers() {
		if (!_useDoubleBuffering)
			return;

		_frameBuffer =
			_frameBuffer == _frameBuffers[0]
				? _frameBuffers[1]
				: _frameBuffers[0];
	}

	void BufferedRenderer::updateFromTarget() {
		Renderer::updateFromTarget();

		_flushingChunkHeight = computeFlushingChunkHeight();
		_frameBufferLength = computeFrameBufferLength();

		reallocateFrameBuffers();
	}

	uint8_t* BufferedRenderer::getFrameBuffer() const {
		return _frameBuffer;
	}

	size_t BufferedRenderer::getFrameBufferLength() const {
		return _frameBufferLength;
	}

	int32_t BufferedRenderer::getPixelIndex(const int32_t x, const int32_t y) const {
		return y * getTarget()->getSize().getWidth() + x;
	}

	int32_t BufferedRenderer::getPixelIndex(const Point& point) const {
		return getPixelIndex(point.getX(), point.getY());
	}
	
	uint16_t BufferedRenderer::computeFlushingChunkHeight() const {
		#ifdef YOBA_SYSTEM_MCU
			// Note: on ESP32 S3 max transaction length is 32 kb

			const auto& size = getTarget()->getSize();
			const auto BPM = Color::getBytesPerModel(getTarget()->getColorModel());

			// Checking for most popular resolutions
			if (size.getWidth() == 80 && size.getHeight() == 160) {
				switch (BPM) {
					case 1: return 160;
					case 2: return 160;
					default: return 160 / 2;
				}
			}
			else if (size.getWidth() == 240 && size.getHeight() == 320) {
				switch (BPM) {
					case 1: return 320 / 4;
					case 2: {
						#ifdef CONFIG_IDF_TARGET_ESP32S3
							return 320 / 5;
						#else
							return 320 / 4;
						#endif
					}
					default: return 320 / 10;
				}
			}
			else if (size.getWidth() == 320 && size.getHeight() == 480) {
				switch (BPM) {
					case 1: return 480 / 5;
					case 2: return 480 / 10;
					default: return 480 / 15;
				}
			}
			// Something retarded
			else {
				return getTarget()->getSize().getHeight() / 10;
			}
		#else
			return getTarget()->getSize().getHeight();
		#endif
	}

	uint16_t BufferedRenderer::getFlushingChunkHeight() const {
		return _flushingChunkHeight;
	}
}