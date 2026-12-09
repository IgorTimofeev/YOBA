#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_ESP_IDF

#include <cstdio>
#include <cstring>
#include <limits>
#include <assert.h>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <driver/gpio.h>
#include <hal/gpio_ll.h>

#include <esp_heap_caps.h>
#include <esp_timer.h>
#include <esp_log.h>

#include <driver/spi_master.h>
#include <driver/i2c_master.h>

namespace YOBA {
	// -------------------------------- System --------------------------------

	void Timer::delayMs(const uint32_t duration) {
		vTaskDelay(pdMS_TO_TICKS(duration));
	}

	uint64_t Timer::getTimeUs() {
		return static_cast<uint64_t>(esp_timer_get_time());
	}

	void Memory::reallocate(
		uint8_t*& buffer,
		const size_t length

		#ifdef YOBA_SYSTEM_PSRAM
			, const bool usePSRAM
		#endif
	) {
		if (buffer)
			heap_caps_free(buffer);

		#ifdef YOBA_SYSTEM_PSRAM
			buffer = static_cast<uint8_t*>(heap_caps_malloc(
				length,
				usePSRAM
					? (MALLOC_CAP_SPIRAM | MALLOC_CAP_DMA | MALLOC_CAP_CACHE_ALIGNED)
					: (MALLOC_CAP_DMA | MALLOC_CAP_CACHE_ALIGNED)
			));

		#else
			buffer = static_cast<uint8_t*>(heap_caps_malloc(length, MALLOC_CAP_DMA | MALLOC_CAP_CACHE_ALIGNED));

		#endif

		assert(buffer != nullptr && "Failed to allocate memory");
	}

	// -------------------------------- GPIO --------------------------------

	void GPIO::setMode(const uint8_t pin, const PinMode mode) {
		gpio_config_t config {};
		config.pin_bit_mask = 1ULL << pin;
		config.mode = mode == PinMode::input ? GPIO_MODE_INPUT : GPIO_MODE_OUTPUT;
		config.pull_up_en = GPIO_PULLUP_ENABLE;
		config.pull_down_en = GPIO_PULLDOWN_DISABLE;
		config.intr_type = GPIO_INTR_DISABLE;

		gpio_config(&config);
	}

	bool GPIO::read(uint8_t pin) {
		return gpio_get_level(static_cast<gpio_num_t>(pin));
	}

	void GPIO::write(uint8_t pin, const bool value) {
		gpio_set_level(static_cast<gpio_num_t>(pin), value);
	}

	void GPIO::addInterruptHandler(uint8_t pin, void(*callback)(void* arg), void* args) {
		gpio_install_isr_service(0);
		gpio_set_intr_type(static_cast<gpio_num_t>(pin), GPIO_INTR_ANYEDGE);
		gpio_isr_handler_add(static_cast<gpio_num_t>(pin), callback, args);
	}

	// -------------------------------- SPI --------------------------------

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
		interfaceConfig.queue_size = _maxAsyncTransactionCount;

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

		_asyncTransactionHead = (_asyncTransactionHead + 1) % _maxAsyncTransactionCount;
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
		if (_asyncTransactionCount < _maxAsyncTransactionCount)
			return true;

		return waitOneUnchecked();
	}

	bool SPIDevice::waitOne() {
		if (_asyncTransactionCount == 0)
			return true;

		return waitOneUnchecked();
	}

	bool SPIDevice::waitAll() {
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

	// -------------------------------- I2C --------------------------------

	void I2CDevice::setup(
		const uint8_t SDAPin,
		const uint8_t SCLPin,
		const uint16_t address,
		const uint32_t frequencyHz
	) {
		_SCLPin = SCLPin;
		_SDAPin = SDAPin;
		_address = address;
		_frequencyHz = frequencyHz;

		i2c_master_bus_config_t busConfig {};
		busConfig.i2c_port = I2C_NUM_0;
		busConfig.sda_io_num = static_cast<gpio_num_t>(_SDAPin);
		busConfig.scl_io_num = static_cast<gpio_num_t>(_SCLPin);
		busConfig.clk_source = I2C_CLK_SRC_DEFAULT;
		busConfig.glitch_ignore_cnt = 7;
		busConfig.flags.enable_internal_pullup = true;
		busConfig.flags.allow_pd = false;

		// May be already initialized
		i2c_new_master_bus(&busConfig, &_busHandle);

		i2c_device_config_t deviceConfig {};
		deviceConfig.dev_addr_length = I2C_ADDR_BIT_LEN_7;
		deviceConfig.device_address = _address;
		deviceConfig.scl_speed_hz = _frequencyHz;

		ESP_ERROR_CHECK(i2c_master_bus_add_device(_busHandle, &deviceConfig, &_deviceHandle));
	}

	bool I2CDevice::read(const std::span<uint8_t> data) const {
		return ESP_ERROR_CHECK_WITHOUT_ABORT(i2c_master_receive(_deviceHandle, data.data(), data.size(), 1'000)) == ESP_OK;
	}

	bool I2CDevice::write(const std::span<const uint8_t> data) const {
		return ESP_ERROR_CHECK_WITHOUT_ABORT(i2c_master_transmit(_deviceHandle, data.data(), data.size(), 1'000)) == ESP_OK;
	}
}

#endif