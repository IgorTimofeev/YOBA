#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_MCU

#include <YOBA/Hardware/Displays/Display.hpp>

namespace YOBA {
	void Display::setup(
		DisplayInterface* displayInterface,

		const Size& nativeSize,
		const Rotation rotation,
		const ColorModel colorModel,
		const PixelOrder pixelOrder
	) {
		_interface = displayInterface;

		RenderingTarget::setup(
			nativeSize,
			rotation,
			colorModel,
			pixelOrder
		);
	}
}

#endif