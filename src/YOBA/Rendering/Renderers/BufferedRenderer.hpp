#pragma once

#include <functional>

#include <YOBA/System.hpp>
#include <YOBA/Rendering/Renderers/Renderer.hpp>
#include <YOBA/Core/Rectangle.hpp>

namespace YOBA {
	class BufferedRenderer : public virtual Renderer {
		public:
			/**
			* @param usePSRAM Enables allocation of frame buffers in externally connected PSRAM (pseudo-static RAM).
			* No shit, PSRAM is awesome for working with high-resolution color screens, and it lets you save precious
			* internal RAM for more important things like pictures of anime girls or whatever.
			* However, PSRAM is generally slower - so FPS will also be lower. Try to find a balance - If your MCU
			* have enough internal RAM for small screens like 320x240, turn this option off.
			* If your MCU doesn't have PSRAM, enabling this option will have no effect.
			* @param useDoubleBuffering Enables allocation of 2 screen buffers instead of 1. The first will be used by
			* the CPU to render the current frame, in order to squeeze the maximum juice out of it.
			* The second buffer with finished frame will be asynchronously sent to the screen.
			* This options makes sense when rendering complex graphics that put enough load
			* on the CPU for the difference to be noticeable.
			*/
			void setup(
				const bool usePSRAM = false,
				const bool useDoubleBuffering = false
			);

			uint8_t getFrameBufferCount() const;
			uint8_t** getFrameBuffers();

			size_t getFrameBufferLength() const;
			uint8_t* getFrameBuffer() const;

			int32_t getPixelIndex(const int32_t x, const int32_t y) const;
			int32_t getPixelIndex(const Point& point) const;

			uint16_t getFlushingChunkHeight() const;

		protected:
			bool _usePSRAM = false;
			bool _useDoubleBuffering = false;

			uint8_t _frameBufferCount = 0;
			// Hardcoding as 2 for now, because using heap just for allocating 1 extra buffer ptr is ridiculous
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
