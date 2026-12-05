#pragma once

#include <cstdlib>
#include <cstring>

#include <YOBA/Rendering/Renderers/BufferedRenderer.hpp>

namespace YOBA {
	class MonochromeBufferedRenderer : public BufferedRenderer {
		public:
			void clear(const Color* color) override;
			void setPixel(const Point& position, const Color* color) override;
			void flush() override;

		protected:
			void computeFrameBufferLength() override;
			void setPixelUnsafe(const Point& point, const Color* color) const;
	};
}