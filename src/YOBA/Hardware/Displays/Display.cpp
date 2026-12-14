#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_MCU

#include <YOBA/Hardware/Displays/Display.hpp>

namespace YOBA {
	void Display::setup(
		DisplayInterface* interface,

		const Size& nativeSize,
		const Rotation rotation,
		const ColorModel colorModel,
		const PixelOrder pixelOrder
	) {
		_interface = interface;

		RenderingTarget::setup(
			nativeSize,
			rotation,
			colorModel,
			pixelOrder
		);
	}

	void Display::waitForFlush() {
		_interface->waitForAll();
	}
}

#endif