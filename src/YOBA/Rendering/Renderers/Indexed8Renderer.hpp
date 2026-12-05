#pragma once

#include <YOBA/Rendering/Renderers/IndexedRenderer.hpp>

namespace YOBA {
	class Indexed8Renderer : public IndexedRenderer<uint8_t, uint16_t> {
		public:
			explicit Indexed8Renderer(uint8_t paletteLength);

			void setPixel(const Point& position, const Color* color) override;
			void strokeHorizontalLine(const Point& position, uint16_t length, const Color* color) override;
			void strokeVerticalLine(const Point& position, uint16_t length, const Color* color) override;
			void fillRectangle(const Rectangle& bounds, const Color* color) override;
			void clear(const Color* color) override;
			void putImage(const Rectangle& bounds, const Image* image) override;
			void flush() override;

			// Original generation algo can be found here:
			// https://github.com/MightyPirates/OpenComputers/blob/49ae4fe850e25e8eb98e62b2ac0abefaf8893102/src/main/scala/li/cil/oc/util/PackedColor.scala#L124-L141
			void setOpenComputersPaletteColors();

		protected:
			void computePaletteIndicesBufferLength() override;

			void setPixelUnsafe(const Point& point, const Color* color);
	};
}