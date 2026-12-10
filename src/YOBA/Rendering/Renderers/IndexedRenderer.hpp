#pragma once

#include <cstdlib>
#include <cstring>

#include <YOBA/Rendering/Renderers/BufferedRenderer.hpp>
#include <YOBA/System.hpp>

namespace YOBA {
	template<typename TIndex, typename TValue>
	class IndexedRenderer : public BufferedRenderer {
		public:
			explicit IndexedRenderer(TIndex paletteColorCount) : _paletteColorCount(paletteColorCount) {

			}

			void updateFromTargetSize() override {
				BufferedRenderer::updateFromTargetSize();

				reallocatePaletteIndicesBuffer();
				reallocatePalette();
			}

			uint8_t* getPaletteIndicesBuffer() const {
				return _paletteIndicesBuffer;
			}

			size_t getPaletteIndicesBufferLength() const {
				return _paletteIndicesBufferLength;
			}

			virtual TIndex getPaletteIndex(const Color* color) {
				switch (color->getModel()) {
					case ColorModel::indexed8:
						return reinterpret_cast<const Indexed8Color*>(color)->getIndex();

					default:
						return 0;
				}
			}

			TValue getPaletteValue(TIndex index) {
				switch (getTarget()->getColorModel()) {
					case ColorModel::RGB565:
						return *(reinterpret_cast<TValue*>(_paletteBuffer) + index);

					case ColorModel::RGB666:
						return *(reinterpret_cast<TValue*>(_paletteBuffer) + index);

					default:
						return 0;
				}
			}

			void setPaletteValue(TIndex index, TValue value) {
				switch (getTarget()->getColorModel()) {
					case ColorModel::RGB565: {
						reinterpret_cast<TValue*>(_paletteBuffer)[index] = value;
						break;
					}
					case ColorModel::RGB666: {
						reinterpret_cast<TValue*>(_paletteBuffer)[index] = value;
						break;
					}
					default:
						_paletteBuffer[index] = 0;
						break;
				}
			}

			void setPaletteColor(TIndex index, const RGB888Color& color) {
				switch (getTarget()->getColorModel()) {
					case ColorModel::RGB565:
						setPaletteValue(index, color.toRGB565().getValue());
						break;

					case ColorModel::RGB666:
						setPaletteValue(index, color.toRGB666().getValue());
						break;

					default:
						setPaletteValue(index, 0);
						break;
				}
			}

			void setPaletteColors(const std::initializer_list<RGB888Color> colors) {
				uint16_t index = 0;

				for (const auto& color : colors) {
					setPaletteColor(index, color);
					index++;
				}
			}

			void setPaletteColors(const std::initializer_list<uint32_t> colors) {
				uint16_t index = 0;

				for (const auto& color : colors) {
					setPaletteColor(index, RGB888Color(color));
					index++;
				}
			}

			TIndex getPaletteColorCount() const {
				return _paletteColorCount;
			}

			uint8_t* getPalette() const {
				return _paletteBuffer;
			}

		protected:
			size_t _frameBufferHeight = 0;

			uint8_t* _paletteBuffer = nullptr;
			TIndex _paletteColorCount;

			uint8_t* _paletteIndicesBuffer = nullptr;
			size_t _paletteIndicesBufferLength = 0;

			void computeFrameBufferLength() override {
				_frameBufferHeight = _target->getSize().getHeight() / 10;

				_frameBufferLength =
					getTarget()->getSize().getWidth()
					* _frameBufferHeight
					* Color::getBytesPerModel(getTarget()->getColorModel());
			}

			virtual void computePaletteIndicesBufferLength() = 0;

		private:
			void reallocatePaletteIndicesBuffer() {
				if (!getTarget())
					return;

				computePaletteIndicesBufferLength();

				Memory::reallocate(
					_paletteIndicesBuffer,
					_paletteIndicesBufferLength

					#ifdef YOBA_SYSTEM_PSRAM
						, _usePSRAM
					#endif
				);
			}

			void reallocatePalette() {
				if (!getTarget())
					return;

				const size_t paletteBufferLength = _paletteColorCount * Color::getBytesPerModel(getTarget()->getColorModel());

				Memory::reallocate(
					_paletteBuffer,
					paletteBufferLength
					
					#ifdef YOBA_SYSTEM_PSRAM
						, _usePSRAM
					#endif
				);
			}
	};
}