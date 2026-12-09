#pragma once

#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_ESP_IDF

#include <cstdint>
#include <functional>
#include <span>
#include <cassert>

#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>
#include <freertos/task.h>

#include <driver/gpio.h>

#include <driver/spi_master.h>
#include <driver/i2c_master.h>

#include <esp_attr.h>
#include <esp_log.h>

namespace YOBA {
	class Timer {
		public:
			static void delayMs(uint32_t duration);
			static uint64_t getTimeUs();
	};

	class Memory {
		public:
			static void reallocate(
				uint8_t*& buffer,
				const size_t length

				#ifdef YOBA_SYSTEM_PSRAM
					, const bool usePSRAM
				#endif
			);
	};

	class GPIO {
		public:
			enum class PinMode : uint8_t {
				input,
				output
			};

			static void setMode(uint8_t pin, GPIO::PinMode mode);
			static bool read(uint8_t pin);
			static void write(uint8_t pin, bool value);
			static void addInterruptHandler(uint8_t pin, void(*callback)(void* arg), void* args);
	};

	class SPIDevice {
		public:
			virtual ~SPIDevice() = default;

			void setup(
				const uint8_t MOSIPin,
				const uint8_t SCKPin,
				const int8_t SSPin,
				const int8_t DCPin,

				const uint8_t busIndex,
				const uint8_t mode,
				const uint32_t frequencyHz
			);

			size_t getMaxTransferSize() const;

			bool waitOne();
			bool waitAll();

			bool write(uint8_t data);
			bool write(std::span<const uint8_t> data);
			bool writeCommand(const uint8_t command);

		private:
			int8_t _DCPin {};
			size_t _maxTransferSize = 0;

			spi_device_handle_t _deviceHandle {};

			static IRAM_ATTR void DCTransactionPreCallback(spi_transaction_t* transaction);
			static IRAM_ATTR void DCTransactionPostCallback(spi_transaction_t* transaction);

			// Ring buffer for async transactions
			constexpr static uint8_t _maxAsyncTransactionCount = 8;
			spi_transaction_t asyncTransactions[_maxAsyncTransactionCount] {};
			uint8_t _asyncTransactionHead = 0;
			uint8_t _asyncTransactionCount = 0;

			bool waitOneUnchecked();
			bool waitOneIfLimitReached();

			spi_transaction_t* prepareNextTransaction();
			bool enqueueTransaction(spi_transaction_t*);
			bool enqueueByte(uint8_t data, intptr_t user);
	};

	class I2CDevice {
		public:
			void setup(
				const uint8_t SDAPin,
				const uint8_t SCLPin,
				const uint16_t address,
				const uint32_t frequencyHz
			);

			bool read(const std::span<uint8_t> data) const;
			bool write(const std::span<const uint8_t> data) const;

		private:
			uint8_t _SCLPin = 0;
			uint8_t _SDAPin = 0;
			uint16_t _address = 0;
			uint32_t _frequencyHz = 0;

			i2c_master_bus_handle_t _busHandle {};
			i2c_master_dev_handle_t _deviceHandle {};
	};
}

#endif