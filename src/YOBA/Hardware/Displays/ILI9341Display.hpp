#pragma once

#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_MCU

#include <cstdint>
#include <span>

#include <YOBA/Hardware/Displays/Display.hpp>
#include <YOBA/Hardware/Displays/InvertibleDisplay.hpp>
#include <YOBA/Core/Rectangle.hpp>

namespace YOBA {
	class ILI9341Display : public Display, public InvertibleDisplay {
		public:
			void setup(
				DisplayInterface* displayInterface,

				const Size& nativeSize = Size(240, 320),
				Rotation rotation = Rotation::none,
				ColorModel colorModel = ColorModel::RGB565
			);

			void turnOn() const;
			void turnOff() const;
			void setInverted(bool value) override;
			void flush(const Rectangle& bounds, const std::span<const uint8_t> pixelData) override;

		protected:
			void onRotationChanged() override;

		private:
			constexpr static uint8_t COMMAND_COLMOD = 0x3A;

			constexpr static uint8_t COMMAND_INVOFF = 0x20;
			constexpr static uint8_t COMMAND_INVON = 0x21;

			constexpr static uint8_t COMMAND_CASET = 0x2A; // Column address set
			constexpr static uint8_t COMMAND_RASET = 0x2B; // Row address set
			constexpr static uint8_t COMMAND_RAMWR = 0x2C; // RAM write
			constexpr static uint8_t COMMAND_RAMWRC = 0x3C; // RAM write continue

			/* MY, MX, MV, ML, BGR, MH, X, X */
			constexpr static uint8_t COMMAND_MADCTL = 0x36;
			constexpr static uint8_t COMMAND_MADCTL_MY = 0x80;
			constexpr static uint8_t COMMAND_MADCTL_MX = 0x40;
			constexpr static uint8_t COMMAND_MADCTL_MV = 0x20;
			constexpr static uint8_t COMMAND_MADCTL_ML = 0x10;
			constexpr static uint8_t COMMAND_MADCTL_BGR = 0x08;
			constexpr static uint8_t COMMAND_MADCTL_MH = 0x04;

			void writeMADCTLCommand() const;
	};
}

#endif