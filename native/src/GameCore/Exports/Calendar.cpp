#include "GameCore/Exports/Calendar.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "Localization/String.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c78780
Calendar::Calendar()
    : m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c78810
void Calendar::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c79260
unsigned int Calendar::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c79270
unsigned int Calendar::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
