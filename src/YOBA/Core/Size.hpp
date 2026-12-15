#pragma once

#include <cstdint>

#include <YOBA/Core/Vector2.hpp>

namespace YOBA {
	class Size {
		public:
			constexpr Size(const uint16_t width, const uint16_t height) :
				_width(width),
				_height(height)
			{
			
			}
			
			constexpr Size(const uint16_t uniformValue) : Size(uniformValue, uniformValue) {

			}
			
			constexpr Size() : Size(0, 0) {
			
			}

			// Represents size value that should be interpreted by library as "automatically computed" during
			// layout processing. At this moment, there's actually 2 situations when you should use it:
			//
			// 1) When setting element size explicitly by one axis, but wanting to keep automatic calculations by another.
			//    For example, if you call button.setSize({ 100, Size::computed }), the library will keep button
			//    width at 100 pixels, but will continue to adjust its height based on its contents
			//
			// 2) When developing custom layouts, Size::computed represents an infinite value during
			//    measure/arrange pass. For example, when measuring vertical StackLayout I'm telling library that
			//    there's no restrictions by vertical axis via child.onMeasure({ availableSize.getWidth(), Size::computed })
			constexpr static uint16_t computed = 0xFFFF;

			constexpr uint16_t getWidth() const {
				return _width;
			}

			constexpr void setWidth(const uint16_t value) {
				_width = value;
			}

			constexpr uint16_t getHeight() const {
				return _height;
			}

			constexpr void setHeight(const uint16_t value) {
				_height = value;
			}

			constexpr uint16_t getXCenter() const {
				return _width / 2;
			}

			constexpr uint16_t getYCenter() const {
				return _height / 2;
			}

			constexpr Point getCenter() const {
				return {
					getXCenter(),
					getYCenter()
				};
			}

			constexpr uint32_t getSquare() const {
				return _width * _height;
			}

			constexpr Size interpolate(const Size& to, const float& position) const {
				return {
					static_cast<uint16_t>(static_cast<int32_t>(getWidth()) + static_cast<int32_t>(position * static_cast<float>(static_cast<int32_t>(to.getWidth()) - static_cast<int32_t>(getWidth())))),
					static_cast<uint16_t>(static_cast<int32_t>(getHeight()) + static_cast<int32_t>(position * static_cast<float>(static_cast<int32_t>(to.getHeight()) - static_cast<int32_t>(getHeight()))))
				};
			}

			constexpr bool operator==(const Size& rhs) const {
				return _width == rhs._width && _height == rhs._height;
			}

			constexpr bool operator!=(const Size& rhs) const {
				return !(rhs == *this);
			}

		private:
			uint16_t _width;
			uint16_t _height;
	};
}