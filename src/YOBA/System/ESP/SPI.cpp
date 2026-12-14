#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_ESP

#include <YOBA/System/ESP/SPI.hpp>

#include <cstring>
#include <limits>
#include <assert.h>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include <driver/gpio.h>
#include <hal/gpio_ll.h>

#include <esp_log.h>

namespace YOBA {
	void SPIDevice::setup(
		const uint8_t MOSIPin,
		const uint8_t SCKPin,
		const int8_t SSPin,
		const int8_t DCPin,

		const uint8_t busIndex,
		const uint8_t mode,
		const uint32_t frequencyHz
	) {
		_DCPin = DCPin;

		// D/C pin
		if (_DCPin >= 0) {
			GPIO::setMode(_DCPin, GPIO::PinMode::output);
			GPIO::write(_DCPin, true);
		}

		// SPI bus
		spi_bus_config_t busConfig {};
		busConfig.mosi_io_num = MOSIPin;
		busConfig.miso_io_num = GPIO_NUM_NC;
		busConfig.sclk_io_num = SCKPin;
		busConfig.quadwp_io_num = GPIO_NUM_NC;
		busConfig.quadhd_io_num = GPIO_NUM_NC;
		busConfig.max_transfer_sz = 0xFFFF;

		// ESP_ERR_INVALID_STATE means that bus has been already initialized somewhere else
		const auto result = spi_bus_initialize(static_cast<spi_host_device_t>(busIndex), &busConfig, SPI_DMA_CH_AUTO);
		if (result != ESP_OK && result != ESP_ERR_INVALID_STATE) {
			ESP_ERROR_CHECK(result);
			return;
		}

		// SPI device interface
		spi_device_interface_config_t interfaceConfig {};
		interfaceConfig.mode = mode;
		interfaceConfig.clock_speed_hz = frequencyHz;
		interfaceConfig.spics_io_num = SSPin;
		interfaceConfig.flags = SPI_DEVICE_NO_DUMMY;
		interfaceConfig.queue_size = maxAsyncTransactionCount;

		// Only for devices with DC pin
		if (_DCPin >= 0) {
			interfaceConfig.pre_cb = DCTransactionPreCallback;
			interfaceConfig.post_cb = DCTransactionPostCallback;
		}

		ESP_ERROR_CHECK(spi_bus_add_device(static_cast<spi_host_device_t>(busIndex), &interfaceConfig, &_deviceHandle));

		// Computing max transfer size per transaction, it'll be used for chunked I/O
		ESP_ERROR_CHECK(spi_bus_get_max_transaction_len(static_cast<spi_host_device_t>(busIndex), &_maxTransferSize));

		// ESP_LOGI("YOBA", "maxTransferSize: %d", _maxTransferSize);
	}

	void SPIDevice::DCTransactionPreCallback(spi_transaction_t* transaction) {
		const auto DCPin = static_cast<int8_t>(reinterpret_cast<intptr_t>(transaction->user));

		// D/C pin should be used for this transaction
		if (DCPin >= 0)
			gpio_ll_set_level(&::GPIO, DCPin, false);
	}

	void SPIDevice::DCTransactionPostCallback(spi_transaction_t* transaction) {
		const auto DCPin = static_cast<int8_t>(reinterpret_cast<intptr_t>(transaction->user));

		// D/C pin should be used for this transaction
		if (DCPin >= 0)
			gpio_ll_set_level(&::GPIO, DCPin, true);
	}

	size_t SPIDevice::getMaxTransferSize() const {
		return _maxTransferSize;
	}

	spi_transaction_t* SPIDevice::prepareNextTransaction() {
		const auto transaction = &asyncTransactions[_asyncTransactionHead];
		std::memset(transaction, 0, sizeof(spi_transaction_t));

		return transaction;
	}

	bool SPIDevice::enqueueTransaction(spi_transaction_t* transaction) {
		if (ESP_ERROR_CHECK_WITHOUT_ABORT(spi_device_queue_trans(_deviceHandle, transaction, portMAX_DELAY)) != ESP_OK)
			return false;

		_asyncTransactionHead = (_asyncTransactionHead + 1) % maxAsyncTransactionCount;
		_asyncTransactionCount++;

		return true;
	}

	bool SPIDevice::enqueueByte(const uint8_t data, const intptr_t user) {
		const auto transaction = prepareNextTransaction();
		transaction->tx_data[0] = data;
		transaction->flags = SPI_TRANS_USE_TXDATA;
		transaction->length = 8;
		transaction->user = reinterpret_cast<void*>(user);

		return enqueueTransaction(transaction);
	}

	bool SPIDevice::waitOneUnchecked() {
		// Waiting for next async transaction to complete
		spi_transaction_t* t;
		if (ESP_ERROR_CHECK_WITHOUT_ABORT(spi_device_get_trans_result(_deviceHandle, &t, portMAX_DELAY)) != ESP_OK)
			return false;

		// Ready for more
		_asyncTransactionCount--;

		return true;
	}

	bool SPIDevice::waitOneIfLimitReached() {
		if (_asyncTransactionCount < maxAsyncTransactionCount)
			return true;

		return waitOneUnchecked();
	}

	bool SPIDevice::waitForOne() {
		if (_asyncTransactionCount == 0)
			return true;

		return waitOneUnchecked();
	}

	bool SPIDevice::waitForAll() {
		while (_asyncTransactionCount > 0)
			if (!waitOneUnchecked())
				return false;

		return true;
	}

	bool SPIDevice::write(const uint8_t data) {
		if (!waitOneIfLimitReached())
			return false;

		return enqueueByte(data, -1);
	}

	bool SPIDevice::write(const std::span<const uint8_t> data) {
		if (!waitOneIfLimitReached())
			return false;

		const auto transaction = prepareNextTransaction();
		transaction->user = reinterpret_cast<void*>(-1);
		transaction->length = data.size() * 8;

		if (data.size() <= std::size(transaction->tx_data)) {
			std::memcpy(transaction->tx_data, data.data(), data.size());
			transaction->flags = SPI_TRANS_USE_TXDATA;
		}
		else {
			transaction->tx_buffer = data.data();
		}

		return enqueueTransaction(transaction);
	}

	bool SPIDevice::writeCommand(const uint8_t command) {
		if (!waitOneIfLimitReached())
			return false;

		return enqueueByte(command, _DCPin);
	}
}

#endif