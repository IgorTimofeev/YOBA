#include <YOBA/Rendering/Renderers/MonochromeBufferedRenderer.hpp>

namespace YOBA {
	void MonochromeBufferedRenderer::computeFrameBufferLength() {
		_frameBufferLength = _target->getSize().getSquare() / 8;
	}

	void MonochromeBufferedRenderer::flush() {
		_target->flush(
			Rectangle(_target->getSize()),
			{ _frameBuffer, getFrameBufferLength() }
		);
	}

	void MonochromeBufferedRenderer::clear(const Color* color) {
		memset(_frameBuffer, reinterpret_cast<const MonochromeColor*>(color)->getValue() ? 0xFF : 0x00, getFrameBufferLength());
	}

	void MonochromeBufferedRenderer::setPixel(const Point& position, const Color* color) {
		setPixelClipped(
			this,
			position,
			color,
			[](MonochromeBufferedRenderer* renderer, const Point& position, const Color* color) {
				renderer->setPixelUnsafe(position, color);
			}
		);
	}

	void MonochromeBufferedRenderer::setPixelUnsafe(const Point& point, const Color* color) const {
		switch (_target->getPixelOrder()) {
			case PixelOrder::XNormalYNormal: {
				if (reinterpret_cast<const MonochromeColor*>(color)->getValue()) {
					_frameBuffer[point.getX() + (point.getY() / 8) * _target->getSize().getWidth()] |= (1 << (point.getY() & 7));
				}
				else {
					_frameBuffer[point.getX() + (point.getY() / 8) * _target->getSize().getWidth()] &= ~(1 << (point.getY() & 7));
				}

				break;
			}
			case PixelOrder::XNormalYReversed: {
				if (reinterpret_cast<const MonochromeColor*>(color)->getValue()) {
					_frameBuffer[point.getX() + (point.getY() / 8) * _target->getSize().getWidth()] |= (1 << (7 - (point.getY() % 8)));
				}
				else {
					_frameBuffer[point.getX() + (point.getY() / 8) * _target->getSize().getWidth()] &= ~(1 << (7 - (point.getY() % 8)));
				}

				break;
			}
			default:
				break;
		}
	}
}