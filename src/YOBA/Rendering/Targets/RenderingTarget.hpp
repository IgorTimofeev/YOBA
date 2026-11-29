#pragma once

#include <cstdint>
#include <span>

#include <YOBA/Core/Colors.hpp>
#include <YOBA/Core/Rectangle.hpp>
#include <YOBA/Core/Vector2.hpp>
#include <YOBA/Core/Size.hpp>

namespace YOBA {
	enum class Rotation : uint8_t {
		none,
		clockwise90,
		clockwise180,
		clockwise270
	};

	enum class PixelOrder : uint8_t {
		XNormalYNormal,
		YNormalXNormal,

		XNormalYReversed,
		YNormalXReversed,

		XReversedYNormal,
		YReversedXNormal,

		XReversedYReversed,
		YReversedXReversed
	};

	class Renderer;

	class RenderingTarget {
		friend class Renderer;

		public:
			virtual ~RenderingTarget() = default;

			void setup(
				const Size& nativeSize,
				Rotation rotation,
				ColorModel colorModel,
				PixelOrder pixelOrder
			);

			virtual void awaitPreviousFlush();

			virtual void flush(const Rectangle& bounds, const std::span<uint8_t> frameBuffer) = 0;

			PixelOrder getPixelOrder() const;
			ColorModel getColorModel() const;

			const Size& getSize() const;

			void setNativeSize(const Size& size);

			Rotation getRotation() const;
			void setRotation(Rotation value);

			Renderer* getRenderer() const;
			Point applyRotation(const Point& point) const;

			bool operator==(const RenderingTarget& rhs) const;
			bool operator!=(const RenderingTarget& rhs) const;

		protected:
			Size _nativeSize {};
			Size _size {};
			Rotation _rotation = Rotation::none;
			ColorModel _colorModel = ColorModel::RGB565;
			PixelOrder _pixelOrder = PixelOrder::XNormalYNormal;
			Renderer* _renderer = nullptr;

			virtual void onDefaultSizeChanged();
			virtual void onRotationChanged();

		private:
			void updateSizeFromRotation();
			void updateSizeAndRenderer();
	};
}