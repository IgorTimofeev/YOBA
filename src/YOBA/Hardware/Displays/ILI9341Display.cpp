#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_SPI

#include <cstring>

#include <YOBA/Hardware/Displays/ILI9341Display.hpp>
#include <YOBA/System.hpp>

namespace YOBA {
	void ILI9341Display::setup(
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
			_interface->toggleRSTPin(100, 100);

		uint8_t b[16];

		// Power control B, power control = 0, DC_ENA = 1
		b[0] = 0x00;
		b[1] = 0x83;
		b[2] = 0x30;
		_interface->writeCommand(0xCF);
		_interface->write({ b, 3 });

		// Power on sequence control,
		// cp1 keeps 1 frame, 1st frame enable
		// vcl = 0, ddvdh=3, vgh=1, vgl=2
		// DDVDH_ENH=1
		b[0] = 0x64;
		b[1] = 0x03;
		b[2] = 0x12;
		b[3] = 0x81;
		_interface->writeCommand(0xED);
		_interface->write({ b, 4 });

		// Driver timing control A,
		// non-overlap=default +1
		// EQ=default - 1, CR=default
		// pre-charge=default - 1
		b[0] = 0x85;
		b[1] = 0x01;
		b[2] = 0x79;
		_interface->writeCommand(0xE8);
		_interface->write({ b, 3 });

		// Power control A, Vcore=1.6V, DDVDH=5.6V
		b[0] = 0x39;
		b[1] = 0x2C;
		b[2] = 0x00;
		b[3] = 0x34;
		b[4] = 0x02;
		_interface->writeCommand(0xCB);
		_interface->write({ b, 5 });

		// Pump ratio control, DDVDH=2xVCl
		_interface->writeCommand(0xF7);
		_interface->write(0x20);

		// Driver timing control, all=0 unit
		b[0] = 0x00;
		b[1] = 0x00;
		_interface->writeCommand(0xEA);
		_interface->write({ b, 2 });

		// Power control 1, GVDD=4.75V
		_interface->writeCommand(0xC0);
		_interface->write(0x26);

		// Power control 2, DDVDH=VCl*2, VGH=VCl*7, VGL=-VCl*3
		_interface->writeCommand(0xC1);
		_interface->write(0x11);

		// VCOM control 1, VCOMH=4.025V, VCOML=-0.950V
		b[0] = 0x35;
		b[1] = 0x3E;
		_interface->writeCommand(0xC5);
		_interface->write({ b, 2 });

		// VCOM control 2, VCOMH=VMH-2, VCOML=VML-2
		_interface->writeCommand(0xC7);
		_interface->write(0xBE);

		// Memory access control
		writeMADCTLCommand();

		// Inversion
		setInverted(true);

		// Color model
		// 101 - 16 bits per pixel
		// 110 - 18 bits per pixel
		_interface->writeCommand(COMMAND_COLMOD);
		_interface->write(getColorModel() == ColorModel::RGB666 ? 0b01100110 : 0b01010101);

		// Frame rate control, f=fosc, 70Hz fps
		b[0] = 0x00;
		b[1] = 0x1B;
		_interface->writeCommand(0xB1);
		_interface->write({ b, 2 });

		// Enable 3G, disabled
		_interface->writeCommand(0xF2);
		_interface->write(0x08);

		// Gamma set, curve 1
		_interface->writeCommand(0x26);
		_interface->write(0x01);

		// Positive gamma correction
		b[0] = 0x0F;
		b[1] = 0x2A;
		b[2] = 0x28;
		b[3] = 0x08;
		b[4] = 0x0E;
		b[5] = 0x08;
		b[6] = 0x54;
		b[7] = 0xA9;
		b[8] = 0x43;
		b[9] = 0x0A;
		b[10] = 0x0F;
		b[11] = 0x00;
		b[12] = 0x00;
		b[13] = 0x00;
		b[15] = 0x00;
		_interface->writeCommand(0xE0);
		_interface->write({ b, 16 });

		// Negative gamma correction
		b[0] = 0x00;
		b[1] = 0x15;
		b[2] = 0x17;
		b[3] = 0x07;
		b[4] = 0x11;
		b[5] = 0x06;
		b[6] = 0x2B;
		b[7] = 0x56;
		b[8] = 0x3C;
		b[9] = 0x05;
		b[10] = 0x10;
		b[11] = 0x0F;
		b[12] = 0x3F;
		b[13] = 0x3F;
		b[15] = 0x0F;
		_interface->writeCommand(0xE1);
		_interface->write({ b, 16 });

		// Column address set, SC=0, EC=0xEF
		b[0] = 0x00;
		b[1] = 0x00;
		b[2] = 0x00;
		b[3] = 0xEF;
		_interface->writeCommand(0x2A);
		_interface->write({ b, 4 });

		// Page address set, SP=0, EP=0x013F
		b[0] = 0x00;
		b[1] = 0x00;
		b[2] = 0x01;
		b[3] = 0x3f;
		_interface->writeCommand(0x2B);
		_interface->write({ b, 4 });

		// Memory write
		_interface->writeCommand(0x2C);

		// Entry mode set, Low vol detect disabled, normal display
		_interface->writeCommand(0xB7);
		_interface->write(0x07);

		// Display function control
		b[0] = 0x0A;
		b[1] = 0x82;
		b[2] = 0x27;
		b[3] = 0x00;
		_interface->writeCommand(0xB6);
		_interface->write({ b, 4 });

		// Sleep out
		_interface->writeCommand(0x11);
		_interface->write(0x00);

		_interface->waitForAll();

		Timer::delayMs(5);
	}

	void ILI9341Display::onRotationChanged() {
		RenderingTarget::onRotationChanged();

		writeMADCTLCommand();
	}

	void ILI9341Display::writeMADCTLCommand() const {
		// LMAO seems like ILI9341 has reverse color order by default for some reason
		// I.e. without this flag it will interpret 0xRRGGBB color as 0xBBGGRR
		// But it should work the other way around... wtf
		auto data = COMMAND_MADCTL_BGR;

		switch (getRotation()) {
			case Rotation::none:
				data |= COMMAND_MADCTL_MX;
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

	void ILI9341Display::turnOff() const {
		_interface->writeCommand(0x28);
	}

	void ILI9341Display::turnOn() const {
		_interface->writeCommand(0x29);
	}

	void ILI9341Display::setInverted(const bool value) {
		_interface->writeCommand(value ? COMMAND_INVON : COMMAND_INVOFF);
	}

	void ILI9341Display::flush(const Rectangle& bounds, const std::span<const uint8_t> pixelData) {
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
				const auto instance = static_cast<ILI9341Display*>(arg);

				// RAM write
				instance->_interface->writeCommand(chunkIndex > 0 ? COMMAND_RAMWRC : COMMAND_RAMWR);
				instance->_interface->write(chunkPixelData);
			},
			this
		);
	}
}

#endif