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
	}

	void SPIDisplayInterface::setup(
		const uint8_t MOSIPin,
		const uint8_t SCKPin,
		const int8_t SSPin,
		const int8_t DCPin,
		const int8_t RSTPin,

		const uint32_t SPIFrequencyHz
	) {
		setup(
			MOSIPin,
			SCKPin,
			SSPin,
			DCPin,
			RSTPin,

			YOBA_SYSTEM_SPI_DEFAULT_BUS_INDEX,
			0,
			SPIFrequencyHz
		);
	}

	SPIDevice& SPIDisplayInterface::getSPIDevice() {
		return _SPIDevice;
	}

	size_t SPIDisplayInterface::getMaxTransferSize() const {
		return _SPIDevice.getMaxTransferSize();
	}

	bool SPIDisplayInterface::waitForAll() {
		return _SPIDevice.waitForAll();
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
}

#endif