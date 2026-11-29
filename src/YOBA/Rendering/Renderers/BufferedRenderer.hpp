#pragma once

#include <functional>

#include <YOBA/System.hpp>
#include <YOBA/Rendering/Renderers/Renderer.hpp>
#include <YOBA/Core/Rectangle.hpp>

namespace YOBA {
	class BufferedRenderer : public virtual Renderer {
		public:
			void setup(
				const bool usePSRAM = false,
				const bool useDoubleBuffering = false
			);

			uint8_t** getFrameBuffers();

			size_t getFrameBufferLength() const;
			uint8_t* getFrameBuffer() const;

			int32_t getPixelIndex(const int32_t x, const int32_t y) const;
			int32_t getPixelIndex(const Point& point) const;

			uint16_t getFlushingChunkHeight() const;

		protected:
			bool _usePSRAM = false;
			bool _useDoubleBuffering = false;

			uint8_t* _frameBuffers[2] {};
			size_t _frameBufferLength = 0;
			uint8_t* _frameBuffer = nullptr;

			uint16_t _flushingChunkHeight = 0;

			virtual size_t computeFrameBufferLength() const = 0;
			virtual uint16_t computeFlushingChunkHeight() const;

			void updateFromTarget() override;

			void reallocateFrameBuffers();
			void swapFrameBuffers();

		private:

	};
}
