#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_MCU

#include <YOBA/Hardware/Displays/Display.hpp>

namespace YOBA {
	void Display::setup(
		DisplayInterface* displayInterface,

		const Size& size,
		const Rotation rotation,
		const ColorModel colorModel,
		const PixelOrder pixelOrder
	) {
		_interface = displayInterface;

		RenderingTarget::setup(
			size,
			rotation,
			colorModel,
			pixelOrder
		);
	}
}

#endif