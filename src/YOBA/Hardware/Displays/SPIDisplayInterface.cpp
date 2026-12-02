#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_SPI

#include <YOBA/Hardware/Displays/SPIDisplayInterface.hpp>

namespace YOBA {
	void SPIDisplayInterface::setup(
		const uint8_t MOSIPin,
		const uint8_t SCKPin,
		const int8_t SSPin,
		const int8_t DCPin,
		const int8_t RSTPin,

		const uint8_t SPIBusIndex,
		const uint8_t SPIMode,
		const uint32_t SPIFrequencyHz
	) {
		DisplayInterface::setup(
			RSTPin
		);

		_SPIDevice.setup(
			MOSIPin,
			SCKPin,
			SSPin,
			DCPin,

			SPIBusIndex,
			SPIMode,
			SPIFrequencyHz
		);

		computeMaxWriteLength();
	}

	SPIDevice& SPIDisplayInterface::getSPIDevice() {
		return _SPIDevice;
	}

	bool SPIDisplayInterface::write(const uint8_t data) {
		return _SPIDevice.write(data);
	}

	bool SPIDisplayInterface::write(const std::span<const uint8_t> data) {
		return _SPIDevice.write(data);
	}

	bool SPIDisplayInterface::writeCommand(const uint8_t command) {
		return _SPIDevice.writeCommand(command);
	}

	void SPIDisplayInterface::computeMaxWriteLength() {
		// Note: on ESP32 S3 max transaction length is 32 KiB
		#ifdef CONFIG_IDF_TARGET_ESP32S3
			_maxWriteLength = 32 * 1024;
		#else
			_maxWriteLength = 0;
		#endif
	}
}

#endif