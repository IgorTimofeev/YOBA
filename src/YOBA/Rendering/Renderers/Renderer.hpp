#pragma once

#include <string>
#include <functional>
#include <concepts>

#include <YOBA/Rendering/Targets/RenderingTarget.hpp>
#include <YOBA/Core/Size.hpp>
#include <YOBA/Core/Rectangle.hpp>
#include <YOBA/Core/Colors.hpp>
#include <YOBA/Core/Image.hpp>
#include <YOBA/Core/Font.hpp>

namespace YOBA {
	/**
	* @brief Renders single pixel
	*/
	class Renderer {
		friend class RenderingTarget;

		public:
			virtual ~Renderer() = default;

			RenderingTarget* getTarget() const;
			void setTarget(RenderingTarget* value);

			const Rectangle& getClip() const;
			void setClip(const Rectangle& bounds);
			Rectangle pushClip(const Rectangle& bounds);
			void resetClip();

			/**
			* @brief Renders single pixel
			*/
			virtual void setPixel(const Point& position, const Color* color);
			virtual void fillRectangle(const Rectangle& bounds, const Color* color);
			virtual void fillRectangle(const Rectangle& bounds, uint16_t cornerRadius, const Color* color);
			virtual void clear(const Color* color);
			virtual void strokeHorizontalLine(const Point& position, uint16_t length, const Color* color);
			virtual void strokeVerticalLine(const Point& position, uint16_t length, const Color* color);
			virtual void fillChessPatternRectangle(const Rectangle& bounds, const Color* color, uint8_t filledStep = 1, uint8_t transparentStep = 1);
			virtual void fillQuad(const Point& topLeft, const Point& topRight, const Point& bottomRight, const Point& bottomLeft, const Color* color);

			virtual void putImage(const Rectangle& bounds, const Image* image);
			virtual void strokeRectangle(const Rectangle& bounds, const Color* color);
			virtual void strokeRectangle(const Rectangle& bounds, uint16_t cornerRadius, const Color* color);
			// Thanks, AdaFruit!
			virtual void strokeLine(const Point& from, const Point& to, const Color* color);
			virtual void strokeLine(const Point& from, const Point& to, const Color* color, uint8_t thickness);
			virtual void strokeTriangle(const Point& position1, const Point& position2, const Point& position3, const Color* color);
			virtual void strokeCircle(const Point& center, const uint16_t radius, const Color* color);
			virtual void strokeCircle(const Point& center, const uint16_t outerRadius, const uint16_t thickness, const Color* color);

			virtual void fillTriangle(const Point& position1, const Point& position2, const Point& position3, const Color* color);
			virtual void fillCircle(const Point& center, uint16_t radius, const Color* color);

			/**
			* @brief Strokes arc counter-clockwise, started from <b>x = 1, y = 0</b>
			* @code
			*        y
			*        | <- )
			*        |      )
			* -------+------ * x
			*        |
			*        |
			* @endcode
			*/
			virtual void strokeArc(const Point& center, uint16_t radius, float fromAngleRad, float arcMeasureRad, const Color* color);

			virtual void strokeArc(const Point& center, uint16_t outerRadius, uint16_t thickness, float fromAngleRad, float arcMeasureRad, const Color* color);

			virtual void strokeCatmullRomSpline(const Point* points, const size_t pointsLength, const Color* color, const uint16_t segmentsPerCurve = 10, const float tension = 0.5f);

			/**
			* @brief Render single char
			* @param position Position of upper-left corner of the char
			* @param font Font with which the char will be rendered
			* @param color Color with which the char will be rendered
			* @param codepoint UTF-8 codepoint of char
			*/
			virtual void putText(const Point& position, const Font* font, const Color* color, uint32_t codepoint);

			/**
			* @brief Render single char
			* @param position Position of upper-left corner of the char
			* @param font Font with which the char will be rendered
			* @param fontScale Scale factor of font
			* @param color Color with which the char will be rendered
			* @param codepoint UTF-8 codepoint of char
			*/
			virtual void putText(const Point& position, const Font* font, const uint8_t fontScale, const Color* color, uint32_t codepoint);

			/**
			* @brief Render line of UTF-8 text
			* @param position Position of upper-left corner of the first character in text
			* @param font Font with which the text will be rendered
			* @param color Color with which the text will be rendered
			* @param text Text to render
			*/
			virtual void putText(const Point& position, const Font* font, const Color* color, std::string_view text);

			/**
			* @brief Render line of UTF-8 text
			* @param position Position of upper-left corner of the first character in text
			* @param font Font with which the text will be rendered
			* @param fontScale Scale factor of font
			* @param color Color with which the text will be rendered
			* @param text Text to render
			*/
			virtual void putText(const Point& position, const Font* font, const uint8_t fontScale, const Color* color, std::string_view text);

			/**
			* @brief Sends pixel data to assigned <b>RenderingTarget</b>.
			* Must be implemented by every Renderer inheritor.
			*/
			virtual void flush() = 0;

		protected:
			RenderingTarget* _target = nullptr;
			Rectangle _clip {};

			virtual void updateFromTarget();

			/**
			* @brief Renders single pixel as is, without any boundary checks.
			* Must be implemented by every Renderer inheritor.
			*/
			virtual void setPixelUnsafe(const Point& position, const Color* color) = 0;

			// -------------------------------- Methods for rendering with CPU-defined clipping --------------------------------

			template<
				std::derived_from<Renderer> R,
				std::invocable<R*, const Point&, const Color*> F
			>
			inline void setPixelClipped(R* renderer, const Point& position, const Color* color, F renderingFunction) {
				if (_clip.contains(position))
					renderingFunction(renderer, position, color);
			}

			template<
				std::derived_from<Renderer> R,
				std::invocable<R*, const Point&, uint16_t, const Color*> F
			>
			inline void strokeHorizontalLineClipped(R* renderer, const Point& position, const uint16_t length, const Color* color, F renderingFunction) {
				if (
					length == 0
					|| position.getX() > _clip.getX2()
					|| position.getX() + length < _clip.getX()

					|| position.getY() < _clip.getY()
					|| position.getY() > _clip.getY2()
				)
					return;

				const uint16_t x1 = std::max(position.getX(), _clip.getX());

				renderingFunction(
					renderer,
					Point(x1, position.getY()),
					// x2 - x1 + 1
					std::min(position.getX() + length - 1, _clip.getX2()) - x1 + 1,
					color
				);
			}

			template<
				std::derived_from<Renderer> R,
				std::invocable<R*, const Point&, uint16_t, const Color*> F
			>
			inline void strokeVerticalLineClipped(R* renderer, const Point& position, const uint16_t length, const Color* color, F renderingFunction) {
				const auto& clip = getClip();

				if (
					length == 0
					|| position.getX() < clip.getX()
					|| position.getX() > clip.getX2()

					|| position.getY() > clip.getY2()
					|| position.getY() + length < clip.getY()
				)
					return;

				const uint16_t y1 = std::max(position.getY(), clip.getY());

				renderingFunction(
					renderer,
					Point(position.getX(), y1),
					// y2 - y1 + 1
					std::min(position.getY() + length - 1, clip.getY2()) - y1 + 1,
					color
				);
			}

			template<
				std::derived_from<Renderer> R,
				std::invocable<R*, const Rectangle&, const Color*> F
			>
			inline void fillRectangleClipped(R* renderer, const Rectangle& bounds, const Color* color, F renderingFunction) {
				if (bounds.haveZeroSize() || !_clip.intersects(bounds))
					return;

				const auto& intersection = _clip.getIntersection(bounds);

				if (intersection.getWidth() > 1 || intersection.getHeight() > 1) {
					renderingFunction(renderer, intersection, color);
				}
				else if (intersection.getWidth() == 1 && intersection.getHeight() > 1) {
					strokeVerticalLine(intersection.getPosition(), intersection.getHeight(), color);
				}
				else if (intersection.getWidth() > 1 && intersection.getHeight() == 1) {
					strokeHorizontalLine(intersection.getPosition(), intersection.getWidth(), color);
				}
				else {
					setPixel(intersection.getPosition(), color);
				}
			}

		private:
			static float getAtan2Fast(const float y, const float x);
			static Point getCatmullRomPoint(const Point* points, size_t index, float t, float tension);

			void strokeRoundedCorners(const Point& center, int32_t radius, uint8_t corner, const Color* color);
			void fillUpperRoundedCorners(const Point& center, uint16_t radius, int32_t delta, const Color* color);
			void fillLowerRoundedCorners(const Point& center, uint16_t radius, int32_t delta, const Color* color);
			void putMissingGlyph(const Point& position, const Font* font, uint8_t fontScale, const Color* color);
			void putGlyph(const Point& position, const Font* font, uint8_t fontScale, const Color* color, int32_t glyphIndex, const Glyph* glyph);
	};
}