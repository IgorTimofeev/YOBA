#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_GPIO

#include <YOBA/Hardware/Encoder.hpp>
#include <YOBA/System.hpp>
#include <YOBA/UI/Application.hpp>

namespace YOBA {
	// -------------------------------- Value changed event --------------------------------

	EncoderValueChangedEvent::EncoderValueChangedEvent(const int16_t deltaPerSecond) : Event(typeID), _DPS(deltaPerSecond) {

	}

	uint16_t EncoderValueChangedEvent::typeID = registerTypeID();

	int16_t EncoderValueChangedEvent::getDPS() const {
		return _DPS;
	}

	// -------------------------------- Encoder --------------------------------

	Encoder::Encoder(const uint8_t aPin, const uint8_t bPin) :
		_aPin(aPin),
		_bPin(bPin)
	{

	}

	void Encoder::setup() {
		GPIO::setMode(_aPin, GPIO::PinMode::input);
		GPIO::setMode(_bPin, GPIO::PinMode::input);

		GPIO::addInterruptHandler(_aPin, GPIO::InterruptMode::anyEdge, ABInterruptHandler, this);
		GPIO::addInterruptHandler(_bPin, GPIO::InterruptMode::anyEdge, ABInterruptHandler, this);

		_oldAB = readAB();
	}

	void Encoder::tick() {
		if (std::abs(_delta) < _minimumDelta)
			return;

		const auto application = Application::getCurrent();

		const auto time = Timer::getTimeUs();
		const auto deltaTime = static_cast<int32_t>(time - _oldValueTime);
		_oldValueTime = time;

		const auto delta = _delta.exchange(0, std::memory_order_relaxed);
		const auto dps = static_cast<int16_t>(static_cast<int32_t>(delta) * static_cast<int32_t>(1'000'000) / deltaTime);

		EncoderValueChangedEvent event { dps };
		application->pushEvent(&event);

		_delta = 0;
	}

	uint16_t Encoder::getMinimumDelta() const {
		return _minimumDelta;
	}

	void Encoder::setMinimumDelta(const uint16_t value) {
		_minimumDelta = value;
	}

	uint16_t Encoder::getDelta() const {
		return _delta.load(std::memory_order_acquire);
	}

	void Encoder::ABInterruptHandler(void* arg) {
		static_cast<Encoder*>(arg)->onInterrupt();
	}

	void Encoder::onInterrupt() {
		const auto AB = readAB();

		switch (_oldAB | (AB << 2)) {
			// Clockwise
			case 0b0010:
			case 0b0100:
			case 0b1011:
			case 0b1101:
				_delta.fetch_add(1, std::memory_order_relaxed);
				break;

			// Counterclockwise
			case 0b0001:
			case 0b0111:
			case 0b1000:
			case 0b1110:
				_delta.fetch_add(-1, std::memory_order_relaxed);
				break;

			default:
				break;
		}

		_oldAB = AB;
	}

	uint8_t Encoder::readAB() const {
		return (GPIO::read(_aPin) << 1) | GPIO::read(_bPin);
	}

	// -------------------------------- Push down event --------------------------------

	PushButtonEncoderDownEvent::PushButtonEncoderDownEvent() : Event(typeID) {

	}

	uint16_t PushButtonEncoderDownEvent::typeID = registerTypeID();

	// -------------------------------- Push up event --------------------------------

	PushButtonEncoderUpEvent::PushButtonEncoderUpEvent() : Event(typeID) {

	}

	uint16_t PushButtonEncoderUpEvent::typeID = registerTypeID();


	// -------------------------------- PushButtonEncoder --------------------------------

	PushButtonEncoder::PushButtonEncoder(const uint8_t aPin, const uint8_t bPin, const uint8_t swPin): Encoder(aPin, bPin), _swPin(swPin) {

	}

	void PushButtonEncoder::setup() {
		Encoder::setup();

		GPIO::setMode(_swPin, GPIO::PinMode::input);
		GPIO::addInterruptHandler(_swPin, GPIO::InterruptMode::anyEdge, swInterruptHandler, this);

		readPressed();
	}

	void PushButtonEncoder::tick() {
		Encoder::tick();

		if (_pressed == _oldPressed)
			return;

		const auto application = Application::getCurrent();

		if (_pressed) {
			PushButtonEncoderDownEvent event {};
			application->pushEvent(&event);
		}
		else {
			PushButtonEncoderUpEvent event {};
			application->pushEvent(&event);
		}

		_oldPressed = _pressed;
	}

	void PushButtonEncoder::swInterruptHandler(void* args) {
		static_cast<PushButtonEncoder*>(args)->readPressed();
	}

	void PushButtonEncoder::readPressed() {
		_pressed = !GPIO::read(_swPin);
	}

	bool PushButtonEncoder::isPressed() const {
		return _pressed;
	}
}

#endif