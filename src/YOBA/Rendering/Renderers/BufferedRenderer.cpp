#include <YOBA/Rendering/Renderers/BufferedRenderer.hpp>
#include <YOBA/System.hpp>

namespace YOBA {
	void BufferedRenderer::setup(
		const bool useDoubleBuffering

		#ifdef YOBA_SYSTEM_PSRAM
			, const bool usePSRAM
		#endif
	) {
		#ifdef YOBA_SYSTEM_PSRAM
			_usePSRAM = usePSRAM;
		#endif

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
				_frameBufferLength

				#ifdef YOBA_SYSTEM_PSRAM
					, _usePSRAM
				#endif
			);

			Memory::reallocate(
				_frameBuffers[1],
				_frameBufferLength

				#ifdef YOBA_SYSTEM_PSRAM
					, _usePSRAM
				#endif
			);
		}
		else {
			_frameBufferCount = 1;

			Memory::reallocate(
				_frameBuffers[0],
				_frameBufferLength

				#ifdef YOBA_SYSTEM_PSRAM
					, _usePSRAM
				#endif
			);

			_frameBuffers[1] = nullptr;
		}
	}

	void BufferedRenderer::swapFrameBuffers() {
		if (!_useDoubleBuffering)
			return;

		std::swap(_frameBuffers[0], _frameBuffers[1]);
	}

	void BufferedRenderer::updateFromTarget() {
		Renderer::updateFromTarget();

		computeFrameBufferLength();

		reallocateFrameBuffers();
	}

	uint8_t* BufferedRenderer::getCurrentFrameBuffer() const {
		return _frameBuffers[0];
	}

	size_t BufferedRenderer::getFrameBufferLength() const {
		return _frameBufferLength;
	}

	int32_t BufferedRenderer::getPixelIndex(const int32_t x, const int32_t y) const {
		return y * _target->getSize().getWidth() + x;
	}

	int32_t BufferedRenderer::getPixelIndex(const Point& point) const {
		return getPixelIndex(point.getX(), point.getY());
	}

	void BufferedRenderer::flush() {
		if (_useDoubleBuffering) {
			// Waiting until the previous frame is flushed (if it hasn't already)
			_target->waitForFlush();

			// Flushing current frame
			_target->flush(
				Rectangle(_target->getSize()),
				{ getCurrentFrameBuffer(), _frameBufferLength }
			);

			// Swapping current/previous frames
			swapFrameBuffers();
		}
		else {
			// Flushing current frame
			_target->flush(
				Rectangle(_target->getSize()),
				{ getCurrentFrameBuffer(), _frameBufferLength }
			);

			// Waiting for flush instantly
			_target->waitForFlush();
		}
	}
}
