#pragma once

#include <functional>
#include <vector>

#include <YOBA/Rendering/Renderers/Renderer.hpp>
#include <YOBA/UI/Layout.hpp>
#include <YOBA/UI/Traits/BackgroundColorElement.hpp>
#include <YOBA/Hardware/HID.hpp>

namespace YOBA {
	class Application : public Layout, public BackgroundColorElement {
		friend class Element;
		friend class Control;
		friend class Layout;
		friend class Animation;

		public:
			static Application* getCurrent();

			/**
			* @brief This method does several things in order:
			*
			* 1) Invokes onTick() on assigned HIDs like touch screens, buttons and encoders,
			* allowing them to push events and interact with UI elements\n
			* 2) Invokes onTick() on UI elements, allowing them to update their visual state based on time
			* or some other user-defined factors\n
			* 3) Invokes callbacks that were scheduled via invokeLater() in UI thread
			*
			* May have different timings than render(). For better experience, frame rate may reach 60+ Hz,
			* but tick rate of 30 Hz is usually more than enough. For low-performance devices this doesn't really matter.
			*
			* Ideally, main loop should look like this:
			* @code
			* while (true) {
			*   if (tickTimeReached)
			*     tick();
			*
			*   if (renderTimeReached)
			*     render();
			* }
			* @endcode
			*/
			virtual void tick();

			virtual void updateLayout();
			virtual void renderLayout();

			/**
			* @brief This method does several things in order:
			*
			* 1) Invokes updateLayout()\n
			* 2) Invokes renderLayout()\n
			* 3) If something was rendered, invokes flush() on assigned rendering target
			*
			* Ideally, main loop should look like this:
			* @code
			* while (true) {
			*   if (tickTimeReached)
			*     tick();
			*
			*   if (renderTimeReached)
			*     render();
			* }
			* @endcode
			*/
			virtual void render();

			void invalidateLayout() override;
			void invalidateRendering() override;
			void invalidate() override;
			void pushEvent(Event* event);

			Renderer* getRenderer() const;
			void setRenderer(Renderer* value);

			void addHID(HID* hid);

			void invokeLater(const std::function<void()>& func);

			Element* getFocusedElement() const;
			void setFocusedElement(Element* element);

			Element* getCapturedElement() const;
			void setCapturedElement(Element* element);

			bool isLayoutInvalidated() const;
			bool isRenderingInvalidated() const;
			bool isInvalidated() const;

		protected:
			void onRender(Renderer* renderer, const Rectangle& bounds) override;

		private:
			static Application* _current;
			Renderer* _renderer = nullptr;

			bool _layoutInvalidated = true;
			bool _renderingInvalidated = true;
			Element* _capturedElement = nullptr;
			Element* _focusedElement = nullptr;

			std::vector<Animation*> _animations {};
			std::vector<HID*> _HIDs {};
			std::vector<std::function<void()>> _functionsToInvokeLater {};

			void addAnimation(Animation* animation);
			void removeAnimation(Animation* animation);
	};
}