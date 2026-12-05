#pragma once

#include <YOBA/Rendering/Renderers/BufferedRenderer.hpp>

namespace YOBA {
	class ARGBBufferedRenderer : public BufferedRenderer {
		public:
			void setPixel(const Point& position, const Color* color) override;
			void strokeHorizontalLine(const Point& position, uint16_t length, const Color* color) override;
			void strokeVerticalLine(const Point& position, uint16_t length, const Color* color) override;
			void fillRectangle(const Rectangle& bounds, const Color* color) override;
			void clear(const Color* color) override;
			void putImage(const Rectangle& bounds, const Image* image) override;
			void flush() override;

		protected:
			void computeFrameBufferLength() override;
			void setPixelUnsafe(const Point& point, const Color* color) const;
	};
}