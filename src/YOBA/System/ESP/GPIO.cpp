#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_ESP

#include <YOBA/System/ESP/GPIO.hpp>

#include <driver/gpio.h>
#include <hal/gpio_ll.h>

namespace YOBA {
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

	void GPIO::addInterruptHandler(uint8_t pin, const InterruptMode mode, void(*callback)(void* arg), void* args) {
		gpio_install_isr_service(0);

		gpio_int_type_t interruptType;

		switch (mode) {
			case InterruptMode::positiveEdge: interruptType = GPIO_INTR_POSEDGE; break;
			case InterruptMode::negativeEdge: interruptType = GPIO_INTR_NEGEDGE; break;
			default: interruptType = GPIO_INTR_ANYEDGE; break;
		}

		gpio_set_intr_type(static_cast<gpio_num_t>(pin), interruptType);
		gpio_isr_handler_add(static_cast<gpio_num_t>(pin), callback, args);
	}
}

#endif