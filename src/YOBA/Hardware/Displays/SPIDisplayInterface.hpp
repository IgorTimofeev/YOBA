#pragma once

#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_SPI

#include <YOBA/Hardware/Displays/DisplayInterface.hpp>

namespace YOBA {
	class SPIDisplayInterface : public DisplayInterface {
		public:
			/**
			* @param MOSIPin "Master out, slave in" GPIO pin
			* @param SCKPin "Serial clock" GPIO pin
			* @param SSPin "Slave select" GPIO pin. Specify -1 if not connected
			* @param DCPin "Data/command" GPIO pin. Specify -1 if not connected
			* @param RSTPin "Reset" GPIO pin. Specify -1 if not connected
			*
			* @param SPIBusIndex The SPI bus index to use, since most modern MCUs have multiple buses.
			* Note: on the ESP32, buses 0 and 1 can't be used, because they're internally occupied by flash memory and PSRAM.
			* Consider using bus 2 and 3 instead
			*
			* @param SPIMode The CPOL/CPHA combination. The value 0 is usually used, but some displays
			* may require 1
			*
			* @param SPIFrequencyHz The bus frequency at which data will be sent. Many of them work
			* perfectly at 80'000'000 Hz, but some require at max 60'000'000 Hz. Play around
			*/
			void setup(
				const uint8_t MOSIPin,
				const uint8_t SCKPin,
				const int8_t SSPin,
				const int8_t DCPin,
				const int8_t RSTPin,

				const uint8_t SPIBusIndex,
				const uint8_t SPIMode,
				const uint32_t SPIFrequencyHz
			);

			SPIDevice& getSPIDevice();

			size_t getMaxTransferSize() const override;
			bool write(const uint8_t data) override;
			bool write(const std::span<const uint8_t> data) override;
			bool writeCommand(const uint8_t command) override;

		private:
			SPIDevice _SPIDevice {};

			using DisplayInterface::setup;
	};
}

#endif