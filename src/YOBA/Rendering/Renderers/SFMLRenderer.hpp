#pragma once

#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_SFML

#include <YOBA/Core.hpp>
#include <YOBA/Rendering/Renderers/Renderer.hpp>
#include <YOBA/Rendering/Targets/SFMLRenderingTarget.hpp>

namespace YOBA {
	class SFMLRenderer : public virtual Renderer {
		public:
			void clear(const Color* color) override;
			void fillRectangle(const Rectangle& bounds, const Color* color) override;
			void putImage(const Rectangle& bounds, const Image* image) override;
			void setPixel(const Point& position, const Color* color) override;
			void strokeHorizontalLine(const Point& position, const uint16_t length, const Color* color) override;
			void strokeVerticalLine(const Point& position, const uint16_t length, const Color* color) override;
			void flush() override;

		protected:
			void setPixelUnsafe(const Point& position, const Color* color) override;

		private:

	};
}

#endif