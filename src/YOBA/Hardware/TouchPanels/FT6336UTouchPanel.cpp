/**************************************************************************/
/*!
  @file     FT6336U.cpp
  Author: Atsushi Sasaki (https://github.com/aselectroworks)
  License: MIT (see LICENSE)
*/
/**************************************************************************/

#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_I2C

#include <YOBA/System.hpp>
#include <YOBA/UI/Application.hpp>
#include <YOBA/Core/Events/PointerEvent.hpp>
#include <YOBA/Core/Events/PinchEvent.hpp>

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

	uint8_t FT6336UTouchPanel::readTouchNumber() const {
		return readByte(TD_STATUS) & 0x0F;
	}

// Touch 1 functions
	uint16_t FT6336UTouchPanel::readTouch1X() const {
		uint8_t buffer[2];
		buffer[0] = readByte(TOUCH1_XH);
		buffer[1] = readByte(TOUCH1_XL);

		return (buffer[0] & 0x0f) << 8 | buffer[1];
	}

	uint16_t FT6336UTouchPanel::readTouch1Y() const {
		uint8_t buffer[2];
		buffer[0] = readByte(TOUCH1_YH);
		buffer[1] = readByte(TOUCH1_YL);

		return (buffer[0] & 0x0f) << 8 | buffer[1];
	}

	uint8_t FT6336UTouchPanel::readTouch1Event() const {
		return readByte(TOUCH1_XH) >> 6;
	}

	uint8_t FT6336UTouchPanel::readTouch1ID() const {
		return readByte(TOUCH1_YH) >> 4;
	}

	uint8_t FT6336UTouchPanel::readTouch1Weight() const {
		return readByte(TOUCH1_WEIGHT);
	}

	uint8_t FT6336UTouchPanel::readTouch1Misc() const {
		return readByte(TOUCH1_MISC) >> 4;
	}

// Touch 2 functions
	uint16_t FT6336UTouchPanel::readTouch2X() const {
		uint8_t buffer[2];
		buffer[0] = readByte(TOUCH2_XH);
		buffer[1] = readByte(TOUCH2_XL);

		return (buffer[0] & 0x0f) << 8 | buffer[1];
	}

	uint16_t FT6336UTouchPanel::readTouch2Y() const {
		uint8_t buffer[2];
		buffer[0] = readByte(TOUCH2_YH);
		buffer[1] = readByte(TOUCH2_YL);

		return (buffer[0] & 0x0f) << 8 | buffer[1];
	}

	uint8_t FT6336UTouchPanel::readTouch2Event() const {
		return readByte(TOUCH2_XH) >> 6;
	}

	uint8_t FT6336UTouchPanel::readTouch2ID() const {
		return readByte(TOUCH2_YH) >> 4;
	}

	uint8_t FT6336UTouchPanel::readTouch2Weight() const {
		return readByte(TOUCH2_WEIGHT);
	}

	uint8_t FT6336UTouchPanel::readTouch2Misc() const {
		return readByte(TOUCH2_MISC) >> 4;
	}

	// Mode Parameter Register
	uint8_t FT6336UTouchPanel::readTouchThreshold() const {
		return readByte(ID_G_THGROUP);
	}

	uint8_t FT6336UTouchPanel::readFilterCoefficient() const {
		return readByte(ID_G_THDIFF);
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

		return ((buffer[0] & 0x0f) << 8) | buffer[1];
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

	uint8_t FT6336UTouchPanel::readByte(const uint8_t addr) const {
		uint8_t buffer = addr;

		_I2CDevice.write({ &buffer, 1 });
		_I2CDevice.read({ &buffer, 1 });

		return buffer;
	}

	void FT6336UTouchPanel::writeByte(const uint8_t addr, const uint8_t data) const {
		const uint8_t buffer[2] {
			addr,
			data
		};

		_I2CDevice.write({ buffer, 2 });
	}

	// ------------------------------------------------------------------------

	void FT6336UTouchPanel::interruptHandler(void* args) {
		static_cast<FT6336UTouchPanel*>(args)->_interrupted = true;
	}

	Point FT6336UTouchPanel::readOrientedPoint1(const RenderingTarget* target) const {
		return target->applyRotation(Point(
			readTouch1X(),
			readTouch1Y()
		));
	}

	Point FT6336UTouchPanel::readOrientedPoint2(const RenderingTarget* target) const {
		return target->applyRotation(Point(
			readTouch2X(),
			readTouch2Y()
		));
	}

	void FT6336UTouchPanel::tick() {
		if (!_interrupted)
			return;

		_interrupted = false;

		const auto application = Application::getCurrent();
		const auto renderingTarget = application->getRenderer()->getTarget();

		const auto isDown1 = readTouch1Event() == 2;
		const auto isDown2 = readTouch2Event() == 2;

		if (isDown1) {
			if (isDown2) {
				// Pinch drag
				if (_wasPinched) {
					const auto& point1 = readOrientedPoint1(renderingTarget);
					const auto& point2 = readOrientedPoint2(renderingTarget);

					if (
						point1 != _touchPoints[0].getPosition()
						|| point2 != _touchPoints[1].getPosition()
					) {

						_touchPoints[0].setPosition(point1);
						_touchPoints[1].setPosition(point2);

						PinchDragEvent event {
							_touchPoints[0].getPosition(),
							_touchPoints[1].getPosition()
						};

						application->pushEvent(&event);
					}
				}
				// Pinch down
				else {
					_wasPinched = true;

					_touchPoints[0].setDown(true);
					_touchPoints[0].setPosition(readOrientedPoint1(renderingTarget));

					_touchPoints[1].setDown(true);
					_touchPoints[1].setPosition(readOrientedPoint2(renderingTarget));

					PinchDownEvent event {
						_touchPoints[0].getPosition(),
						_touchPoints[1].getPosition()
					};

					application->pushEvent(&event);
				}
			}
			else {
				// Pinch up
				if (_wasPinched) {
					_wasPinched = false;

					_touchPoints[1].setDown(false);
					_touchPoints[1].setPosition(readOrientedPoint2(renderingTarget));

					PinchUpEvent event {
						_touchPoints[0].getPosition(),
						_touchPoints[1].getPosition()
					};

					application->pushEvent(&event);
				}
				// Touch drag
				else if (_wasTouched) {
					const auto& point1 = readOrientedPoint1(renderingTarget);

					if (point1 != _touchPoints[0].getPosition()) {
						_touchPoints[0].setPosition(point1);

						PointerDragEvent event {
							_touchPoints[0].getPosition()
						};

						application->pushEvent(&event);
					}
				}
				// Touch down
				else {
					_wasTouched = true;

					_touchPoints[0].setDown(true);
					_touchPoints[0].setPosition(readOrientedPoint1(renderingTarget));

					PointerDownEvent event {
						_touchPoints[0].getPosition()
					};

					application->pushEvent(&event);
				}
			}
		}
		else {
			// Pinch up
			if (_wasPinched) {
				_wasPinched = false;

				_touchPoints[1].setDown(false);
				_touchPoints[1].setPosition(readOrientedPoint2(renderingTarget));

				PinchUpEvent event {
					_touchPoints[0].getPosition(),
					_touchPoints[1].getPosition()
				};

				application->pushEvent(&event);
			}

			// Touch up
			if (_wasTouched) {
				_wasTouched = false;

				_touchPoints[0].setDown(false);
				_touchPoints[0].setPosition(readOrientedPoint1(renderingTarget));

				PointerUpEvent event {
					_touchPoints[0].getPosition()
				};

				application->pushEvent(&event);
			}
		}
	}
}

#endif