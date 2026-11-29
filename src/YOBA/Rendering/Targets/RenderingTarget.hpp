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

			/**
			* @param nativeSize Native rendering resolution in pixels without rotation applied
			* @param rotation Rotation (or orientation) enum
			* @param colorModel Defines how color should be packed for transferring
			* @param pixelOrder Defines how pixels be aligned for transferring
			*/
			void setup(
				const Size& nativeSize,
				Rotation rotation,
				ColorModel colorModel,
				PixelOrder pixelOrder
			);

			// For targets with async I/O (like non-blocking SPI): should wait until all previous pixel writing operations will be completed
			// For targets with non-async I/O: should do nothing
			virtual void waitForPixelWriting();

			virtual void writePixels(const Rectangle& bounds, const std::span<uint8_t> pixels) = 0;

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