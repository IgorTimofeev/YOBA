#include <cassert>

#include <YOBA/UI/Selector.hpp>
#include <YOBA/UI/ElementAndParent.hpp>
#include <YOBA/Core/Events/PointerEvent.hpp>

namespace YOBA {
	// -------------------------------- Selector --------------------------------

	Selector::Selector() {
		_itemLayout = this;
	}

	SelectorItem* Selector::getItemAt(const size_t index) const {
		return dynamic_cast<SelectorItem*>((*_itemLayout)[index]);
	}

	int32_t Selector::getIndexOfItem(SelectorItem* item) const {
		return _itemLayout->getIndexOfChild(item);
	}

	void Selector::addItem(SelectorItem* item) const {
		*_itemLayout += item;
	}

	void Selector::insertItem(const size_t index, SelectorItem* item) const {
		_itemLayout->insertChild(index, item);
	}

	void Selector::removeItem(SelectorItem* item) {
		const auto index = getIndexOfItem(item);

		if (index < 0)
			return;

		removeItemAt(index);
	}

	void Selector::removeItemAt(const size_t index) {
		_itemLayout->removeChildAt(index);
	}

	void Selector::removeItems() {
		_itemLayout->removeChildren();
	}

	void Selector::removeAndDeleteItems() {
		_itemLayout->removeAndDeleteChildren();
	}

	int32_t Selector::getSelectedIndex() const {
		return _selectedIndex;
	}

	SelectorItem* Selector::getSelectedItem() const {
		return
			_selectedIndex >= 0
			? getItemAt(_selectedIndex)
			: nullptr;
	}

	void Selector::setSelectedIndex(const int32_t index) {
		if (index == _selectedIndex)
			return;

		_selectedIndex = index;

		updateSelection();

		onSelectionChanged();

		if (_onSelectionChanged)
			_onSelectionChanged();

		invalidate();
	}

	void Selector::selectLast() {
		setSelectedIndex(getItemCount() - 1);
	}

	Layout* Selector::getItemLayout(const Layout* layout) const {
		return _itemLayout;
	}

	void Selector::onSelectionChanged() {

	}

	size_t Selector::getItemCount() const {
		return _itemLayout->getChildrenCount();
	}

	void Selector::setItemLayout(Layout *layout) {
		assert(layout != nullptr && "Value can not be null");

		_itemLayout = layout;
	}

	void Selector::updateSelection() const {
		SelectorItem* item;

		for (size_t i = 0; i < getItemCount(); i++) {
			item = getItemAt(i);

			if (item)
				item->setActive(i == _selectedIndex);
		}
	}

	void Selector::setOnSelectionChanged(const std::function<void()>& onSelectionChanged) {
		_onSelectionChanged = onSelectionChanged;
	}

	// -------------------------------- SelectorItem --------------------------------

	void SelectorItem::onAddedToParent(Parent* parent) {
		_selectorUpdated = false;
	}

	void SelectorItem::onEventBeforeChildren(Event* event) {
		if (event->getTypeID() != PointerUpEvent::typeID)
			return;

		setFocused(true);

		if (getSelector())
			getSelector()->setSelectedIndex(getSelector()->getIndexOfItem(this));

		event->setHandled(true);
	}

	Selector* SelectorItem::getSelector() {
		if (_selectorUpdated)
			return _selector;

		_selector = findParent<Selector>();

		if (_selector)
			_selectorUpdated = true;

		return _selector;
	}
}
