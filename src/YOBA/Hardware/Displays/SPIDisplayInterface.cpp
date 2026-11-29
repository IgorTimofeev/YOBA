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

		const uint8_t SPIBusNumber,
		const uint8_t SPIMode,
		const uint32_t SPIFrequencyHz
	) {
		_DCPin = DCPin;

		DisplayInterface::setup(
			RSTPin
		);

		_SPIDevice.setup(
			MOSIPin,
			SCKPin,
			SSPin,

			SPIBusNumber,
			SPIMode,
			SPIFrequencyHz
		);

		// D/C pin
		if (_DCPin >= 0) {
			GPIO::setMode(_DCPin, GPIO::PinMode::output);
			GPIO::write(_DCPin, false);
		}
	}

	SPIDevice& SPIDisplayInterface::getSPIDevice() {
		return _SPIDevice;
	}

	int8_t SPIDisplayInterface::getDCPin() const {
		return _DCPin;
	}

	bool SPIDisplayInterface::awaitWriting() {
		return _SPIDevice.waitAllAsync();
	}

	bool SPIDisplayInterface::write(const uint8_t data) {
		return _SPIDevice.writeAsync(data);
	}

	bool SPIDisplayInterface::write(const std::span<const uint8_t> data) {
		return _SPIDevice.writeAsync(data);
	}

	bool SPIDisplayInterface::writeCommand(const uint8_t command) {
		_SPIDevice.waitAllAsync();

		setDCPinState(false);
		const auto result = _SPIDevice.write(command);
		setDCPinState(true);

		return result;
	}

	void SPIDisplayInterface::setDCPinState(const bool state) const {
		GPIO::write(_DCPin, state);
	}
}

#endif