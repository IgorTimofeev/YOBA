#pragma once

#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_ESP

#include <cstdint>
#include <functional>
#include <span>

#include <driver/spi_master.h>

#include <esp_attr.h>

namespace YOBA {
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

			constexpr static uint8_t maxAsyncTransactionCount = 10;

			size_t getMaxTransferSize() const;

			bool waitForOne();
			bool waitForAll();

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
			spi_transaction_t asyncTransactions[maxAsyncTransactionCount] {};
			uint8_t _asyncTransactionHead = 0;
			uint8_t _asyncTransactionCount = 0;

			bool waitOneUnchecked();
			bool waitOneIfLimitReached();

			spi_transaction_t* prepareNextTransaction();
			bool enqueueTransaction(spi_transaction_t*);
			bool enqueueByte(uint8_t data, intptr_t user);
	};
}

#endif