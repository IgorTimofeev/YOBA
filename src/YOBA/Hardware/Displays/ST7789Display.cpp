#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_SPI

#include <cstring>
#include <functional>

#include <YOBA/Hardware/Displays/ST7789Display.hpp>
#include <YOBA/System.hpp>

namespace YOBA {
	void ST7789Display::setup(
		DisplayInterface* displayInterface,

		const Size& nativeSize,
		const Rotation rotation,
		const ColorModel colorModel
	) {
		Display::setup(
			displayInterface,

			nativeSize,
			rotation,
			colorModel,
			PixelOrder::YNormalXNormal
		);

		// Reset pin
		if (_interface->getRSTPin() >= 0)
			_interface->toggleRSTPin(10, 12);

		uint8_t data[14];

		_interface->writeCommand(COMMAND_SLPOUT); // Sleep out

		_interface->waitForAll();

		Timer::delayMs(10);

		_interface->writeCommand(COMMAND_NORON); // Normal display mode on

		//------------------------------ Display and color format --------------------------------

		writeMADCTLCommand();

		// JLX240 display datasheet
		data[0] = 0x0A;
		data[1] = 0x82;
		_interface->writeCommand(0xB6);
		_interface->write({ data, 2 });

		data[0] = 0x00;
		data[1] = 0xE0; // 5 to 6-bit conversion: r0 = r5, b0 = b5
		_interface->writeCommand(COMMAND_RAMCTRL);
		_interface->write({ data, 2 });

		_interface->writeCommand(COMMAND_COLMOD);
		_interface->write(0x55);

		// _interface->waitAll();
		// Timer::delayMs(10);

		//-------------------------------- Frame rate --------------------------------

		data[0] = 0x0C;
		data[1] = 0x0C;
		data[2] = 0x00;
		data[3] = 0x33;
		data[4] = 0x33;
		_interface->writeCommand(COMMAND_PORCTRL);
		_interface->write({ data, 5 });

		// Voltages: VGH / VGL
		_interface->writeCommand(COMMAND_GCTRL);
		_interface->write(0x35);

		//-------------------------------- Power --------------------------------

		// JLX240 display datasheet
		_interface->writeCommand(COMMAND_VCOMS);
		_interface->write(0x28);

		_interface->writeCommand(COMMAND_LCMCTRL);
		_interface->write(0x0C);

		data[0] = 0x01;
		data[1] = 0xFF;
		_interface->writeCommand(COMMAND_VDVVRHEN);
		_interface->write({ data, 2 });

		// Voltage VRHS
		_interface->writeCommand(COMMAND_VRHS);
		_interface->write(0x10);

		_interface->writeCommand(COMMAND_VDVSET);
		_interface->write(0x20);

		_interface->writeCommand(COMMAND_FRCTR2);
		_interface->write(0x0F);

		data[0] = 0xA4;
		data[1] = 0xA1;
		_interface->writeCommand(COMMAND_PWCTRL1);
		_interface->write({ data, 2 });

		// -------------------------------- Gamma --------------------------------

		data[0] = 0xd0;
		data[1] = 0x00;
		data[2] = 0x02;
		data[3] = 0x07;
		data[4] = 0x0a;
		data[5] = 0x28;
		data[6] = 0x32;
		data[7] = 0x44;
		data[8] = 0x42;
		data[9] = 0x06;
		data[10] = 0x0e;
		data[11] = 0x12;
		data[12] = 0x14;
		data[13] = 0x17;
		_interface->writeCommand(COMMAND_PVGAMCTRL);
		_interface->write({ data, 14 });

		data[0] = 0xd0;
		data[1] = 0x00;
		data[2] = 0x02;
		data[3] = 0x07;
		data[4] = 0x0a;
		data[5] = 0x28;
		data[6] = 0x31;
		data[7] = 0x54;
		data[8] = 0x47;
		data[9] = 0x0e;
		data[10] = 0x1c;
		data[11] = 0x17;
		data[12] = 0x1b;
		data[13] = 0x1e;
		_interface->writeCommand(COMMAND_NVGAMCTRL);
		_interface->write({ data, 14 });

		_interface->writeCommand(COMMAND_INVOFF);

		data[0] = 0x00;
		data[1] = 0x00;
		data[2] = 0x00;
		data[3] = 0xEF;
		_interface->writeCommand(COMMAND_CASET);
		_interface->write({ data, 4 });

		data[0] = 0x00;
		data[1] = 0x00;
		data[2] = 0x01;
		data[3] = 0x3F;
		_interface->writeCommand(COMMAND_RASET);
		_interface->write({ data, 4 });

		_interface->waitForAll();
	}

	void ST7789Display::onRotationChanged() {
		RenderingTarget::onRotationChanged();

		writeMADCTLCommand();
	}

	void ST7789Display::turnOff() const {
		_interface->writeCommand(COMMAND_DISPOFF);
	}

	void ST7789Display::turnOn() const {
		_interface->writeCommand(COMMAND_DISPON);
	}

	void ST7789Display::setInverted(const bool value) {
		_interface->writeCommand(value ? COMMAND_INVON : COMMAND_INVOFF);
	}

	void ST7789Display::writeMADCTLCommand() const {
		uint8_t data = COMMAND_MADCTL_BGR;

		switch (getRotation()) {
			case Rotation::none:
				break;

			case Rotation::clockwise90:
				data |= COMMAND_MADCTL_MX | COMMAND_MADCTL_MY | COMMAND_MADCTL_MV;
				break;

			case Rotation::clockwise180:
				data |= COMMAND_MADCTL_MY;
				break;

			case Rotation::clockwise270:
				data |= COMMAND_MADCTL_MV;
				break;

			default:
				break;
		}

		_interface->writeCommand(COMMAND_MADCTL);
		_interface->write(data);
	}

	void ST7789Display::flush(const Rectangle& bounds, const std::span<const uint8_t> pixelData) {
		uint8_t data[4];

		// Column address set
		const auto x2 = bounds.getX2();

		data[0] = bounds.getX() >> 8;
		data[1] = bounds.getX() & 0xFF;
		data[2] = x2 >> 8;
		data[3] = x2 & 0xFF;

		_interface->writeCommand(COMMAND_CASET);
		_interface->write({ data, 4 });

		// Page address set
		const auto y2 = bounds.getY2();

		data[0] = bounds.getY() >> 8;
		data[1] = bounds.getY() & 0xFF;
		data[2] = y2 >> 8;
		data[3] = y2 & 0xFF;

		_interface->writeCommand(COMMAND_RASET);
		_interface->write({ data, 4 });

		_interface->writeByChunks(
			this,
			bounds,
			pixelData,
			[](
				const size_t chunkIndex,
				const size_t chunkCount,
				const Rectangle& chunkBounds,
				const std::span<const uint8_t> chunkPixelData,
				void* arg
			) {
				const auto instance = static_cast<ST7789Display*>(arg);

				// RAM write
				instance->_interface->writeCommand(chunkIndex > 0 ? COMMAND_RAMWRC : COMMAND_RAMWR);
				instance->_interface->write(chunkPixelData);
			},
			this
		);
	}
}

#endif