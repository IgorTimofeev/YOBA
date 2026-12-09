#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_ESP

#include <YOBA/System/ESP/I2C.hpp>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

namespace YOBA {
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