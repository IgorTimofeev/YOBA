#include <YOBA/Rendering/Renderers/BufferedRenderer.hpp>
#include <YOBA/System.hpp>

namespace YOBA {
	void BufferedRenderer::setup(
		const bool usePSRAM
	) {
		_usePSRAM = usePSRAM;
	}

	void BufferedRenderer::reallocateFrameBuffer() {
		Memory::reallocate(
			_frameBuffer,
			_frameBufferLength

			#ifdef YOBA_SYSTEM_PSRAM
				, _usePSRAM
			#endif
		);
	}

	void BufferedRenderer::updateFromTarget() {
		Renderer::updateFromTarget();

		computeFrameBufferLength();

		reallocateFrameBuffer();
	}

	uint8_t* BufferedRenderer::getFrameBuffer() const {
		return _frameBuffer;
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
}