#pragma once

#include <functional>

#include <YOBA/System.hpp>
#include <YOBA/Rendering/Renderers/Renderer.hpp>
#include <YOBA/Core/Rectangle.hpp>

namespace YOBA {
	class BufferedRenderer : public virtual Renderer {
		public:
			/**
			* @param useDoubleBuffering Enables allocation of 2 screen buffers instead of 1. The first one will be
			* used to render current frame, while the second one with pre-rendered frame will be
			* asynchronously sent to the screen. Such approach will squeeze maximum juice out of CPU,
			* but the difference will be noticeable only when rendering complex graphics that put gives CPU enough load
			*
			* @param usePSRAM Enables allocation of frame buffers in externally connected PSRAM (pseudo-static RAM).
			* No shit, PSRAM is awesome for working with high-resolution color screens, and it lets you save precious
			* internal RAM for more important things like pictures of anime girls or whatever.
			* However, PSRAM is generally slower - so FPS will also be lower. Try to find a balance - If your MCU
			* have enough internal RAM for small screens like 320x240, turn this option off.
			* If your MCU doesn't have PSRAM, enabling this option will have no effect.
			*/
			void setup(
				const bool useDoubleBuffering = false

				#ifdef YOBA_SYSTEM_PSRAM
					, const bool usePSRAM = false
				#endif
			);

			void updateFromTargetSize() override;

			uint8_t getFrameBufferCount() const;
			uint8_t** getFrameBuffers();

			size_t getFrameBufferLength() const;
			uint8_t* getCurrentFrameBuffer() const;

			int32_t getPixelIndex(const int32_t x, const int32_t y) const;
			int32_t getPixelIndex(const Point& point) const;

			void flush() override;

		protected:
			#ifdef YOBA_SYSTEM_PSRAM
				bool _usePSRAM = false;
			#endif

			bool _useDoubleBuffering = false;

			uint8_t _frameBufferCount = 0;
			// Hardcoding as 2 for now, because using heap just for allocating 1 extra buffer ptr is ridiculous
			uint8_t* _frameBuffers[2] {};

			size_t _frameBufferLength = 0;

			virtual void computeFrameBufferLength() = 0;

			void reallocateFrameBuffers();
			void swapFrameBuffers();

		private:

	};
}
