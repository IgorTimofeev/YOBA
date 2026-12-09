#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_I2C

#include <array>

#include <YOBA/System.hpp>
#include <YOBA/UI/Application.hpp>
#include <YOBA/Core/Events/PointerEvent.hpp>
#include <YOBA/Core/Events/PinchEvent.hpp>

#include <YOBA/Rendering/Targets/RenderingTarget.hpp>
#include <YOBA/Hardware/TouchPanels/FT6336UTouchPanel.hpp>

namespace YOBA {
	void FT6336UTouchPanel::setup(
		const uint8_t SDAPin,
		const uint8_t SCLPin,
		const int8_t RSTPin,
		const uint8_t INTPin,

		const uint8_t I2CAddress,
		const uint32_t I2CFrequencyHz
	) {
		_I2CDevice.setup(
			SDAPin,
			SCLPin,
			I2CAddress,
			I2CFrequencyHz
		);

		// Interrupt
		_INTPin = INTPin;

		GPIO::setMode(_INTPin, GPIO::PinMode::input);
		GPIO::addInterruptHandler(_INTPin, GPIO::InterruptMode::negativeEdge, interruptHandler, this);

		// Reset
		_RSTPin = RSTPin;

		if (_RSTPin >= 0) {
			GPIO::setMode(_RSTPin, GPIO::PinMode::output);

			GPIO::write(_RSTPin, false);
			Timer::delayMs(10);

			GPIO::write(_RSTPin, true);
			Timer::delayMs(10);
		}

		// Do we need some delay? Hmmm
		// sleep(500);

		// ESP_LOGI("FT", "touch detect thr: %d", readTouchDetectThreshold());
		// ESP_LOGI("FT", "touch coord dif thr: %d", readTouchDifferentialThreshold());
	}

	FT6336UDeviceMode FT6336UTouchPanel::readDeviceMode() const {
		const auto value = (readByte(DEVICE_MODE) & 0x70) >> 4;

		return value == 0b000 ? FT6336UDeviceMode::workingMode : FT6336UDeviceMode::factoryMode;
	}

	void FT6336UTouchPanel::writeDeviceMode(const FT6336UDeviceMode mode) const {
		const auto value = mode == FT6336UDeviceMode::workingMode ? 0b000 : 0b100;

		writeByte(DEVICE_MODE, (value & 0x07) << 4);
	}

	uint8_t FT6336UTouchPanel::readGestureID() const {
		return readByte(GEST_ID);
	}

	uint8_t FT6336UTouchPanel::readTDStatus() const {
		return readByte(TD_STATUS);
	}

	uint16_t FT6336UTouchPanel::readTouch1X() const {
		return readCoordinate(TOUCH1_XH);
	}

	uint16_t FT6336UTouchPanel::readTouch1Y() const {
		return readCoordinate(TOUCH1_YH);
	}

	uint8_t FT6336UTouchPanel::readTouch1Event() const {
		return getTouchEventFromRawData(readByte(TOUCH1_XH));
	}

	uint8_t FT6336UTouchPanel::readTouch1ID() const {
		return getTouchIDFromRawData(readByte(TOUCH1_YH));
	}

	uint8_t FT6336UTouchPanel::readTouch1Weight() const {
		return readByte(TOUCH1_WEIGHT);
	}

	uint8_t FT6336UTouchPanel::readTouch1Misc() const {
		return readByte(TOUCH1_MISC) >> 4;
	}

	uint16_t FT6336UTouchPanel::readTouch2X() const {
		return readCoordinate(TOUCH2_XH);
	}

	uint16_t FT6336UTouchPanel::readTouch2Y() const {
		return readCoordinate(TOUCH2_YH);
	}

	uint8_t FT6336UTouchPanel::readTouch2Event() const {
		return getTouchEventFromRawData(readByte(TOUCH2_XH));
	}

	uint8_t FT6336UTouchPanel::readTouch2ID() const {
		return getTouchIDFromRawData(readByte(TOUCH2_YH));
	}

	uint8_t FT6336UTouchPanel::readTouch2Weight() const {
		return readByte(TOUCH2_WEIGHT);
	}

	uint8_t FT6336UTouchPanel::readTouch2Misc() const {
		return readByte(TOUCH2_MISC) >> 4;
	}

	uint8_t FT6336UTouchPanel::readTouchDetectThreshold() const {
		return readByte(ID_G_THGROUP);
	}

	void FT6336UTouchPanel::writeTouchDetectThreshold(const uint8_t value) const {
		writeByte(ID_G_THGROUP, value);
	}

	uint8_t FT6336UTouchPanel::readTouchDifferentialThreshold() const {
		return readByte(ID_G_THDIFF);
	}

	void FT6336UTouchPanel::writeTouchDifferentialThreshold(const uint8_t value) const {
		writeByte(ID_G_THDIFF, value);
	}

	FT6336UPowerControlMode FT6336UTouchPanel::readPowerControlMode() const {
		return readByte(ID_G_CTRL) == 0 ? FT6336UPowerControlMode::keepActiveMode : FT6336UPowerControlMode::switchToMonitorMode;
	}

	void FT6336UTouchPanel::writePowerCtrlMode(const FT6336UPowerControlMode mode) const {
		writeByte(ID_G_CTRL, mode == FT6336UPowerControlMode::keepActiveMode ? 0 : 1);
	}

	uint8_t FT6336UTouchPanel::readTimePeriodEnterMonitor() const {
		return readByte(ID_G_TIME_ENTER_MONITOR);
	}

	uint8_t FT6336UTouchPanel::readActivePeriod() const {
		return readByte(ID_G_PERIODACTIVE);
	}

	uint8_t FT6336UTouchPanel::readMonitorPeriod() const {
		return readByte(ID_G_PERIODMONITOR);
	}

	// Gesture Parameters
	uint8_t FT6336UTouchPanel::readRadianValue() const {
		return readByte(ID_G_RADIAN_VALUE);
	}

	void FT6336UTouchPanel::writeRadianValue(const uint8_t val) const {
		writeByte(ID_G_RADIAN_VALUE, val);
	}

	uint8_t FT6336UTouchPanel::readOffsetLeftRight() const {
		return readByte(ID_G_L_R_OFFSET);
	}

	void FT6336UTouchPanel::writeOffsetLeftRight(const uint8_t val) const {
		writeByte(ID_G_L_R_OFFSET, val);
	}

	uint8_t FT6336UTouchPanel::readOffsetUpDown() const {
		return readByte(ID_G_U_D_OFFSET);
	}

	void FT6336UTouchPanel::writeOffsetUpDown(const uint8_t val) const {
		writeByte(ID_G_U_D_OFFSET, val);
	}

	uint8_t FT6336UTouchPanel::readDistanceLeftRight() const {
		return readByte(ID_G_DISTANCE_LEFT_RIGHT);
	}

	void FT6336UTouchPanel::writeDistanceLeftRight(const uint8_t val) const {
		writeByte(ID_G_DISTANCE_LEFT_RIGHT, val);
	}

	uint8_t FT6336UTouchPanel::readDistanceUpDown() const {
		return readByte(ID_G_DISTANCE_UP_DOWN);
	}

	void FT6336UTouchPanel::writeDistanceUpDown(const uint8_t val) const {
		writeByte(ID_G_DISTANCE_UP_DOWN, val);
	}

	uint8_t FT6336UTouchPanel::readDistanceZoom() const {
		return readByte(ID_G_ZOOM_DIS_SQR);
	}

	void FT6336UTouchPanel::writeDistanceZoom(const uint8_t val) const {
		writeByte(ID_G_ZOOM_DIS_SQR, val);
	}

	// System Information
	uint16_t FT6336UTouchPanel::readLibraryVersion() const {
		uint8_t buffer[2];
		buffer[0] = readByte(ID_G_LIB_VERSION_H);
		buffer[1] = readByte(ID_G_LIB_VERSION_L);

		return ((buffer[0] & 0x0F) << 8) | buffer[1];
	}

	uint8_t FT6336UTouchPanel::readChipID() const {
		return readByte(ID_G_CIPHER);
	}

	FT6336UGMode FT6336UTouchPanel::readGMode() const {
		return readByte(ID_G_MODE) == 0 ? FT6336UGMode::pollingMode : FT6336UGMode::triggerMode;
	}

	void FT6336UTouchPanel::writeGMode(const FT6336UGMode mode) const {
		writeByte(ID_G_MODE, mode == FT6336UGMode::pollingMode ? 0 : 1);
	}

	uint8_t FT6336UTouchPanel::readPWRMode() const {
		return readByte(ID_G_PMODE);
	}

	uint8_t FT6336UTouchPanel::readFirmwareID() const {
		return readByte(ID_G_FIRMID);
	}

	uint8_t FT6336UTouchPanel::readFocaltechID() const {
		return readByte(ID_G_FT5201ID);
	}

	uint8_t FT6336UTouchPanel::readReleaseCodeID() const {
		return readByte(ID_G_RELEASE_CODE_ID);
	}

	void FT6336UTouchPanel::read(const uint8_t addr, const std::span<uint8_t> buffer) const {
		_I2CDevice.write({ &addr, 1 });
		_I2CDevice.read(buffer);
	}

	uint8_t FT6336UTouchPanel::readByte(const uint8_t reg) const {
		uint8_t buffer = reg;

		read(reg, { &buffer, 1});

		return buffer;
	}

	void FT6336UTouchPanel::writeByte(const uint8_t reg, const uint8_t data) const {
		const std::array<uint8_t, 2> buffer {
			reg,
			data
		};

		_I2CDevice.write(buffer);
	}

	uint16_t FT6336UTouchPanel::getTouchCoordinateFromRawData(const uint8_t* data) {
		return ((data[0] & 0x0F) << 8) | data[1];
	}

	uint8_t FT6336UTouchPanel::getTouchEventFromRawData(const uint8_t touchXH) {
		return touchXH >> 6;
	}

	uint8_t FT6336UTouchPanel::getTouchIDFromRawData(const uint8_t touchYH) {
		return touchYH >> 4;
	}

	uint16_t FT6336UTouchPanel::readCoordinate(const uint8_t regH) const {
		std::array<uint8_t, 2> buffer {};
		read(regH, buffer);

		return getTouchCoordinateFromRawData(buffer.data());
	}

	void FT6336UTouchPanel::getTouchDataFromRawData(const RenderingTarget* renderingTarget, const uint8_t* data, TouchData& touchData) {
		touchData.isDown = getTouchEventFromRawData(*data) == 2;
		touchData.ID = getTouchIDFromRawData(*data);

		touchData.position = renderingTarget->applyRotation({
			getTouchCoordinateFromRawData(data),
			getTouchCoordinateFromRawData(data + 2),
		});
	}

	void FT6336UTouchPanel::readTouchDataInBatch(const RenderingTarget* renderingTarget, TouchData& touchData1, TouchData& touchData2) const {
		constexpr static uint8_t range = TOUCH2_YL - TOUCH1_XH + 1;
		constexpr static uint8_t touch2Offset = TOUCH2_XH - TOUCH1_XH;

		// Reading entire [TOUCH1_XH, TOUCH2_YL] range
		std::array<uint8_t, range> buffer {};
		read(TOUCH1_XH, buffer);

		getTouchDataFromRawData(renderingTarget, buffer.data(), touchData1);
		getTouchDataFromRawData(renderingTarget, buffer.data() + touch2Offset, touchData2);
	}

	// ------------------------------------------------------------------------

	void FT6336UTouchPanel::interruptHandler(void* args) {
		static_cast<FT6336UTouchPanel*>(args)->_interrupted = true;
	}

	void FT6336UTouchPanel::tick() {
		if (!_interrupted)
			return;

		_interrupted = false;

		const auto application = Application::getCurrent();

		TouchData touchData[2] {
			{},
			{}
		};
		
		readTouchDataInBatch(application->getRenderer()->getTarget(), touchData[0], touchData[1]);

		if (touchData[0].isDown) {
			if (touchData[1].isDown) {
				// Pinch drag
				if (_isPinchDown) {
					if (
						touchData[0].position != _prevTouchPositions[0]
						|| touchData[1].position != _prevTouchPositions[1]
					) {
						_prevTouchPositions[0] = touchData[0].position;
						_prevTouchPositions[1] = touchData[1].position;

						PinchDragEvent event {
							_prevTouchPositions[0],
							_prevTouchPositions[1]
						};

						application->pushEvent(&event);
					}
				}
				// Pinch down
				else {
					_isPinchDown = true;

					_prevTouchPositions[0] = touchData[0].position;
					_prevTouchPositions[1] = touchData[1].position;

					PinchDownEvent event {
						_prevTouchPositions[0],
						_prevTouchPositions[1]
					};

					application->pushEvent(&event);
				}
			}
			else {
				// Pinch up
				if (_isPinchDown) {
					_isPinchDown = false;

					_prevTouchPositions[1] = touchData[1].position;

					PinchUpEvent event {
						_prevTouchPositions[0],
						_prevTouchPositions[1]
					};

					application->pushEvent(&event);
				}
				// Pointer drag
				else if (_isPointerDown) {
					if (touchData[0].position != _prevTouchPositions[0]) {
						_prevTouchPositions[0] = touchData[0].position;

						PointerDragEvent event {
							_prevTouchPositions[0]
						};

						application->pushEvent(&event);
					}
				}
				// Pointer down
				else {
					_isPointerDown = true;

					_prevTouchPositions[0] = touchData[0].position;

					PointerDownEvent event {
						_prevTouchPositions[0]
					};

					application->pushEvent(&event);
				}
			}
		}
		else {
			// Pinch up
			if (_isPinchDown) {
				_isPinchDown = false;

				_prevTouchPositions[1] = touchData[1].position;

				PinchUpEvent event {
					_prevTouchPositions[0],
					_prevTouchPositions[1]
				};

				application->pushEvent(&event);
			}

			// Pointer up
			if (_isPointerDown) {
				_isPointerDown = false;

				_prevTouchPositions[0] = touchData[0].position;

				PointerUpEvent event {
					_prevTouchPositions[0]
				};

				application->pushEvent(&event);
			}
		}
	}
}

#endif