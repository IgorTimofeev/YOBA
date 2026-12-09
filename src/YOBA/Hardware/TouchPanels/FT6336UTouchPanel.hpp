// Based on Atsushi Sasaki's work for Arduino: https://github.com/aselectroworks/Arduino-FT6336U
// Rewritten with datasheet-accurate regmap and sequential data reading

#pragma once

#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_I2C

#include <cstdint>
#include <span>

#include <YOBA/Hardware/TouchPanels/TouchPanel.hpp>

#include <YOBA/System.hpp>
#include <YOBA/Core/Vector2.hpp>

namespace YOBA {
	class RenderingTarget;

	enum class FT6336UGMode : uint8_t {
		pollingMode,
		triggerMode
	};

	enum class FT6336UPowerControlMode : uint8_t {
		keepActiveMode,
		switchToMonitorMode
	};

	enum class FT6336UDeviceMode : uint8_t {
		workingMode,
		factoryMode
	};

	class FT6336UTouchPanel : public TouchPanel {
		public:
			constexpr static uint8_t defaultI2CAddress = 0x38;

			void setup(
				uint8_t SDAPin,
				uint8_t SCLPin,
				int8_t RSTPin,
				uint8_t INTPin,

				uint8_t I2CAddress = defaultI2CAddress,
				uint32_t I2CFrequencyHz = 400'000
			);

			void tick() override;

			// -------------------------------- Power --------------------------------

			FT6336UPowerControlMode readPowerControlMode() const;
			void writePowerCtrlMode(FT6336UPowerControlMode mode) const;
			uint8_t readTimePeriodEnterMonitor() const;
			uint8_t readActivePeriod() const;
			uint8_t readMonitorPeriod() const;

			// -------------------------------- Threshold --------------------------------

			uint8_t readTouchDetectThreshold() const;
			// Factory default value: 15
			void writeTouchDetectThreshold(uint8_t value) const;

			uint8_t readTouchDifferentialThreshold() const;
			// Factory default value: 160
			void writeTouchDifferentialThreshold(uint8_t value) const;

			// -------------------------------- Touch 1 --------------------------------

			uint16_t readTouch1X() const;
			uint16_t readTouch1Y() const;
			uint8_t readTouch1Event() const;
			uint8_t readTouch1ID() const;
			uint8_t readTouch1Weight() const;
			uint8_t readTouch1Misc() const;

			// -------------------------------- Touch 2 --------------------------------

			uint16_t readTouch2X() const;
			uint16_t readTouch2Y() const;
			uint8_t readTouch2Event() const;
			uint8_t readTouch2ID() const;
			uint8_t readTouch2Weight() const;
			uint8_t readTouch2Misc() const;

			// -------------------------------- Gestures --------------------------------

			uint8_t readRadianValue() const;
			void writeRadianValue(uint8_t val) const;

			uint8_t readOffsetLeftRight() const;
			void writeOffsetLeftRight(uint8_t val) const;

			uint8_t readOffsetUpDown() const;
			void writeOffsetUpDown(uint8_t val) const;

			uint8_t readDistanceLeftRight() const;
			void writeDistanceLeftRight(uint8_t val) const;

			uint8_t readDistanceUpDown() const;
			void writeDistanceUpDown(uint8_t val) const;

			uint8_t readDistanceZoom() const;
			void writeDistanceZoom(uint8_t val) const;

			// -------------------------------- Hardware shit --------------------------------

			FT6336UDeviceMode readDeviceMode() const;
			void writeDeviceMode(FT6336UDeviceMode mode) const;
			uint8_t readGestureID() const;
			uint8_t readTDStatus() const;
			uint16_t readLibraryVersion() const;
			uint8_t readChipID() const;
			FT6336UGMode readGMode() const;
			void writeGMode(FT6336UGMode mode) const;
			uint8_t readPWRMode() const;
			uint8_t readFirmwareID() const;
			uint8_t readFocaltechID() const;
			uint8_t readReleaseCodeID() const;

		private:
			I2CDevice _I2CDevice {};
			int8_t _RSTPin = 0;
			uint8_t _INTPin = 0;

			// -------------------------------- Interrupts --------------------------------

			volatile bool _interrupted = false;
			static IRAM_ATTR void interruptHandler(void* args);

			// -------------------------------- I/O --------------------------------

			uint8_t readByte(uint8_t reg) const;
			void writeByte(uint8_t reg, uint8_t data) const;
			void read(const uint8_t addr, const std::span<uint8_t> buffer) const;

			// -------------------------------- Touch data processing --------------------------------

			class TouchData {
				public:
					bool isDown;
					uint8_t ID;
					Point position;
			};

			Point _prevTouchPositions[2] {
				{},
				{}
			};

			bool _isPointerDown = false;
			bool _isPinchDown = false;

			static uint16_t getTouchCoordinateFromRawData(const uint8_t* data);

			// 0: Press down
			// 1: Lift up
			// 2: Contact
			// 3: No event
			static uint8_t getTouchEventFromRawData(const uint8_t touchXH);

			static uint8_t getTouchIDFromRawData(const uint8_t touchYH);
			static void getTouchDataFromRawData(const RenderingTarget* renderingTarget, const uint8_t* data, TouchData& touchData);
			uint16_t readCoordinate(const uint8_t regH) const;
			void readTouchDataInBatch(const RenderingTarget* renderingTarget, TouchData& touchData1,  TouchData& touchData2) const;

			// -------------------------------- Commands & registers --------------------------------

			// Control & status
			constexpr static uint8_t DEVICE_MODE              = 0b0000'0000; // 0x00
			constexpr static uint8_t GEST_ID                  = 0b0000'0001; // 0x01
			constexpr static uint8_t TD_STATUS                = 0b0000'0010; // 0x02

			// Touch point 1
			constexpr static uint8_t TOUCH1_XH                = 0b0000'0011; // 0x03
			constexpr static uint8_t TOUCH1_XL                = 0b0000'0100; // 0x04
			constexpr static uint8_t TOUCH1_YH                = 0b0000'0101; // 0x05
			constexpr static uint8_t TOUCH1_YL                = 0b0000'0110; // 0x06
			constexpr static uint8_t TOUCH1_WEIGHT            = 0b0000'0111; // 0x07
			constexpr static uint8_t TOUCH1_MISC              = 0b0000'1000; // 0x08

			// Touch point 2
			constexpr static uint8_t TOUCH2_XH                = 0b0000'1001; // 0x09
			constexpr static uint8_t TOUCH2_XL                = 0b0000'1010; // 0x0A
			constexpr static uint8_t TOUCH2_YH                = 0b0000'1011; // 0x0B
			constexpr static uint8_t TOUCH2_YL                = 0b0000'1100; // 0x0C
			constexpr static uint8_t TOUCH2_WEIGHT            = 0b0000'1101; // 0x0D
			constexpr static uint8_t TOUCH2_MISC              = 0b0000'1110; // 0x0E

			// Reserved
			// 0x3F (0b0011'1111) .. 0x7F (0b0111'1111)

			// Threshold
			constexpr static uint8_t ID_G_THGROUP             = 0b1000'0000; // 0x80
			constexpr static uint8_t ID_G_THPEAK              = 0b1000'0001; // 0x81
			constexpr static uint8_t ID_G_THCAL               = 0b1000'0010; // 0x82
			constexpr static uint8_t ID_G_THWATER             = 0b1000'0011; // 0x83
			constexpr static uint8_t ID_G_THTEMP              = 0b1000'0100; // 0x84
			constexpr static uint8_t ID_G_THDIFF              = 0b1000'0101; // 0x85

			// Power & sampling rate
			constexpr static uint8_t ID_G_CTRL                = 0b1000'0110; // 0x86
			constexpr static uint8_t ID_G_TIME_ENTER_MONITOR  = 0b1000'0111; // 0x87
			constexpr static uint8_t ID_G_PERIODACTIVE        = 0b1000'1000; // 0x88
			constexpr static uint8_t ID_G_PERIODMONITOR       = 0b1000'1001; // 0x89

			// Who knows
			// 0x8A (0b1000'1010) .. 0x91 (0b1001'0001)

			// Gestures
			constexpr static uint8_t ID_G_L_R_OFFSET          = 0b1001'0010; // 0x92
			constexpr static uint8_t ID_G_U_D_OFFSET          = 0b1001'0011; // 0x93
			constexpr static uint8_t ID_G_DISTANCE_LEFT_RIGHT = 0b1001'0100; // 0x94
			constexpr static uint8_t ID_G_DISTANCE_UP_DOWN    = 0b1001'0101; // 0x95
			constexpr static uint8_t ID_G_RADIAN_VALUE        = 0b1001'0110; // 0x96
			constexpr static uint8_t ID_G_ZOOM_DIS_SQR        = 0b1001'0111; // 0x97

			// Resolution & calibration
			constexpr static uint8_t ID_G_MAX_X_HIGH          = 0b1001'1000; // 0x98
			constexpr static uint8_t ID_G_MAX_X_LOW           = 0b1001'1001; // 0x99
			constexpr static uint8_t ID_G_MAX_Y_HIGH          = 0b1001'1010; // 0x9A
			constexpr static uint8_t ID_G_MAX_Y_LOW           = 0b1001'1011; // 0x9B
			constexpr static uint8_t ID_G_K_X_HIGH            = 0b1001'1100; // 0x9C
			constexpr static uint8_t ID_G_K_X_LOW             = 0b1001'1101; // 0x9D
			constexpr static uint8_t ID_G_K_Y_HIGH            = 0b1001'1110; // 0x9E
			constexpr static uint8_t ID_G_K_Y_LOW             = 0b1001'1111; // 0x9F
			constexpr static uint8_t ID_G_AUTO_CLB_MODE       = 0b1010'0000; // 0xA0

			// Chip info, firmware & overall state
			constexpr static uint8_t ID_G_LIB_VERSION_H       = 0b1010'0001; // 0xA1
			constexpr static uint8_t ID_G_LIB_VERSION_L       = 0b1010'0010; // 0xA2
			constexpr static uint8_t ID_G_CIPHER              = 0b1010'0011; // 0xA3
			constexpr static uint8_t ID_G_MODE                = 0b1010'0100; // 0xA4
			constexpr static uint8_t ID_G_PMODE               = 0b1010'0101; // 0xA5
			constexpr static uint8_t ID_G_FIRMID              = 0b1010'0110; // 0xA6
			constexpr static uint8_t ID_G_STATE               = 0b1010'0111; // 0xA7
			constexpr static uint8_t ID_G_FT5201ID            = 0b1010'1000; // 0xA8
			constexpr static uint8_t ID_G_ERR                 = 0b1010'1001; // 0xA9
			constexpr static uint8_t ID_G_CLB                 = 0b1010'1010; // 0xAA

			// Speed & drawing
			constexpr static uint8_t ID_G_STATIC_TH           = 0b1010'1011; // 0xAB
			constexpr static uint8_t ID_G_MID_SPEED_TH        = 0b1010'1100; // 0xAC
			constexpr static uint8_t ID_G_HIGH_SPEED_TH       = 0b1010'1101; // 0xAD
			constexpr static uint8_t ID_G_DRAW_LINE_TH        = 0b1010'1110; // 0xAE
			constexpr static uint8_t ID_G_RELEASE_CODE_ID     = 0b1010'1111; // 0xAF

			// Reserved (are 0xB0-0xB1 duplicated by mistake?)
			// 0xB0 (0b1011'0000) .. 0xFD (0b1111'1101)

			// Logging
			constexpr static uint8_t LOG_MSG_CNT              = 0b1111'1110; // 0xFE
			constexpr static uint8_t LOG_CUR_CHA              = 0b1111'1111; // 0xFF
	};
}

#endif