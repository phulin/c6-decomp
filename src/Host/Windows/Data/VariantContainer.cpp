#include "Reconstruction/inc/Data/VariantContainer.hpp"

#include "Reconstruction/inc/Data/VariantManager.hpp"

namespace Data {

extern VariantManager ms_DefaultManager;

// The slots follow the calls at Civ6 VA 0x396a500 to 0x396a620. BeginChanges
// and EndChanges both call the same slot.
class VariantChangedSignal {
public:
    virtual ~VariantChangedSignal();
    virtual void KeysChanged(unsigned int count, const unsigned int* keys, const TypedVariant* value,
                             VariantContainer* container) = 0;
    virtual void KeysChanged(unsigned int count, const unsigned int* keys, const Variant* value,
                             VariantContainer* container) = 0;
    virtual void BeginChanges() = 0;
    virtual void EndChanges() = 0;
    virtual bool SetState(bool enabled) = 0;
};

// Linux Civ6 VA 0x39686c0
VariantContainer::VariantContainer() : parent(nullptr), manager(nullptr) {}

// Linux Civ6 VA 0x39686e0 0x396a4f0
VariantContainer::~VariantContainer() {}

// Linux Civ6 VA 0x396a500
void VariantContainer::SignalKeyValueChanged(unsigned int key, const TypedVariant* value) {
    if (changed) changed->KeysChanged(1, &key, value, this);
    else if (parent) parent->SignalKeyValueChanged(key, value);
}

// Linux Civ6 VA 0x396a550
void VariantContainer::SignalKeyValueChanged(unsigned int key, const Variant* value) {
    if (changed) changed->KeysChanged(1, &key, value, this);
    else if (parent) parent->SignalKeyValueChanged(key, value);
}

// Linux Civ6 VA 0x396a5a0
void VariantContainer::SetChangedSignalHandler(std::shared_ptr<VariantChangedSignal> handler) {
    if (changed != handler) changed = handler;
}

// Linux Civ6 VA 0x396a600
void VariantContainer::BeginChanges() {
    if (changed) changed->BeginChanges();
}

// Linux Civ6 VA 0x396a610
void VariantContainer::EndChanges() {
    if (changed) changed->BeginChanges();
}

// Linux Civ6 VA 0x396a620
bool VariantContainer::SetChangedSignalState(bool enabled) { return changed ? changed->SetState(enabled) : false; }

// Linux Civ6 VA 0x3968b60
void VariantContainer::SetManager_Base(VariantManager* value) { manager = value ? value : &ms_DefaultManager; }

// Linux Civ6 VA 0x396b580
VariantManager* VariantContainer::GetManager() { return manager; }

// Linux Civ6 VA 0x396b590
const VariantManager* VariantContainer::GetManager() const { return manager; }

// Linux Civ6 VA 0x3963320
VariantManager* VariantContainer::EditManager() const { return manager; }

} // namespace Data
