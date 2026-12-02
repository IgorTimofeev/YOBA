#pragma once

#ifdef YOBA_SYSTEM_MCU

#include <cstdint>
#include <span>

#include <YOBA/Hardware/Displays/Display.hpp>
#include <YOBA/Hardware/Displays/InvertibleDisplay.hpp>
#include <YOBA/Core/Rectangle.hpp>

namespace YOBA {
	class ST7789Display : public Display, public InvertibleDisplay {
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
			void writeMADCTLCommand() const;

			// -------------------------------- Commands --------------------------------

			// Mostly taken from https://github.com/Bodmer/TFT_eSPI/

			constexpr static uint8_t COMMAND_NOP = 0x00;
			constexpr static uint8_t COMMAND_SWRESET = 0x01;
			constexpr static uint8_t COMMAND_RDDID = 0x04;
			constexpr static uint8_t COMMAND_RDDST = 0x09;

			constexpr static uint8_t COMMAND_RDDPM = 0x0A; // Read display power mode
			constexpr static uint8_t COMMAND_RDD_MADCTL = 0x0B; // Read display MADCTL
			constexpr static uint8_t COMMAND_RDD_COLMOD = 0x0C; // Read display pixel format
			constexpr static uint8_t COMMAND_RDDIM = 0x0D; // Read display image mode
			constexpr static uint8_t COMMAND_RDDSM = 0x0E; // Read display signal mode
			constexpr static uint8_t COMMAND_RDDSR = 0x0F; // Read display self-diagnostic result (ST7789V)

			constexpr static uint8_t COMMAND_SLPIN = 0x10;
			constexpr static uint8_t COMMAND_SLPOUT = 0x11;
			constexpr static uint8_t COMMAND_PTLON = 0x12;
			constexpr static uint8_t COMMAND_NORON = 0x13;

			constexpr static uint8_t COMMAND_INVOFF = 0x20;
			constexpr static uint8_t COMMAND_INVON = 0x21;
			constexpr static uint8_t COMMAND_GAMSET = 0x26; // Gamma set
			constexpr static uint8_t COMMAND_DISPOFF = 0x28;
			constexpr static uint8_t COMMAND_DISPON = 0x29;
			constexpr static uint8_t COMMAND_CASET = 0x2A; // Column address set
			constexpr static uint8_t COMMAND_RASET = 0x2B; // Row address set
			constexpr static uint8_t COMMAND_RAMWR = 0x2C; // RAM write
			constexpr static uint8_t COMMAND_RGBSET = 0x2D; // Color setting for 4096, 64K and 262K colors
			constexpr static uint8_t COMMAND_RAMRD = 0x2E;

			constexpr static uint8_t COMMAND_PTLAR = 0x30;
			constexpr static uint8_t COMMAND_VSCRDEF = 0x33; // Vertical scrolling definition (ST7789V)
			constexpr static uint8_t COMMAND_TEOFF = 0x34; // Tearing effect line off
			constexpr static uint8_t COMMAND_TEON = 0x35; // Tearing effect line on
			constexpr static uint8_t COMMAND_MADCTL = 0x36; // Memory data access control
			constexpr static uint8_t COMMAND_MADCTL_MY = 0x80;
			constexpr static uint8_t COMMAND_MADCTL_MX = 0x40;
			constexpr static uint8_t COMMAND_MADCTL_MV = 0x20;
			constexpr static uint8_t COMMAND_MADCTL_ML = 0x10;
			constexpr static uint8_t COMMAND_MADCTL_RGB = 0x00;
			constexpr static uint8_t COMMAND_MADCTL_BGR = 0x08;
			constexpr static uint8_t COMMAND_MADCTL_MH = 0x04;
			constexpr static uint8_t COMMAND_MADCTL_SS = 0x02;
			constexpr static uint8_t COMMAND_MADCTL_GS = 0x01;
			constexpr static uint8_t COMMAND_VSCRSADD = 0x37; // Vertical screoll address
			constexpr static uint8_t COMMAND_IDMOFF = 0x38; // Idle mode off
			constexpr static uint8_t COMMAND_IDMON = 0x39; // Idle mode on
			constexpr static uint8_t COMMAND_RAMWRC = 0x3C; // Memory write continue (ST7789V)
			constexpr static uint8_t COMMAND_RAMRDC = 0x3E; // Memory read continue (ST7789V)
			constexpr static uint8_t COMMAND_COLMOD = 0x3A;

			constexpr static uint8_t COMMAND_RAMCTRL = 0xB0; // RAM control
			constexpr static uint8_t COMMAND_RGBCTRL = 0xB1; // RGB control
			constexpr static uint8_t COMMAND_PORCTRL = 0xB2; // Porch control
			constexpr static uint8_t COMMAND_FRCTRL1 = 0xB3; // Frame rate control
			constexpr static uint8_t COMMAND_PARCTRL = 0xB5; // Partial mode control
			constexpr static uint8_t COMMAND_GCTRL = 0xB7; // Gate control
			constexpr static uint8_t COMMAND_GTADJ = 0xB8; // Gate on timing adjustment
			constexpr static uint8_t COMMAND_DGMEN = 0xBA; // Digital gamma enable
			constexpr static uint8_t COMMAND_VCOMS = 0xBB; // VCOMS setting
			constexpr static uint8_t COMMAND_LCMCTRL = 0xC0; // LCM control
			constexpr static uint8_t COMMAND_IDSET = 0xC1; // ID setting
			constexpr static uint8_t COMMAND_VDVVRHEN = 0xC2; // VDV and VRH command enable
			constexpr static uint8_t COMMAND_VRHS = 0xC3; // VRH set
			constexpr static uint8_t COMMAND_VDVSET = 0xC4; // VDV setting
			constexpr static uint8_t COMMAND_VCMOFSET = 0xC5; // VCOMS offset set
			constexpr static uint8_t COMMAND_FRCTR2 = 0xC6; // FR Control 2
			constexpr static uint8_t COMMAND_CABCCTRL = 0xC7; // CABC control
			constexpr static uint8_t COMMAND_REGSEL1 = 0xC8; // Register value section 1
			constexpr static uint8_t COMMAND_REGSEL2 = 0xCA; // Register value section 2
			constexpr static uint8_t COMMAND_PWMFRSEL = 0xCC; // PWM frequency selection
			constexpr static uint8_t COMMAND_PWCTRL1 = 0xD0; // Power control 1
			constexpr static uint8_t COMMAND_VAPVANEN = 0xD2; // Enable VAP/VAN signal output
			constexpr static uint8_t COMMAND_CMD2EN = 0xDF; // Command 2 enable
			constexpr static uint8_t COMMAND_PVGAMCTRL = 0xE0; // Positive voltage gamma control
			constexpr static uint8_t COMMAND_NVGAMCTRL = 0xE1; // Negative voltage gamma control
			constexpr static uint8_t COMMAND_DGMLUTR = 0xE2; // Digital gamma look-up table for red
			constexpr static uint8_t COMMAND_DGMLUTB = 0xE3; // Digital gamma look-up table for blue
			constexpr static uint8_t COMMAND_GATECTRL = 0xE4; // Gate control
			constexpr static uint8_t COMMAND_SPI2EN = 0xE7; // SPI2 enable
			constexpr static uint8_t COMMAND_PWCTRL2 = 0xE8; // Power control 2
			constexpr static uint8_t COMMAND_EQCTRL = 0xE9; // Equalize time control
			constexpr static uint8_t COMMAND_PROMCTRL = 0xEC; // Program control
			constexpr static uint8_t COMMAND_PROMEN = 0xFA; // Program mode enable
			constexpr static uint8_t COMMAND_NVMSET = 0xFC; // NVM setting
			constexpr static uint8_t COMMAND_PROMACT = 0xFE; // Program action
	};
}

#endif