#include <YOBA/System.hpp>

#ifdef YOBA_SYSTEM_DESKTOP

#include <cstdio>
#include <thread>

namespace YOBA {
	void Memory::reallocate(
		uint8_t*& buffer,
		const size_t length
	) {
		if (buffer)
			delete[] buffer;

		buffer = new uint8_t[length];
	}
}

#endif