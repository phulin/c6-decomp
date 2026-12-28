#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/Calendar.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "Localization/String.hpp"
#include "au/GameCore/Exports/Calendar.cpp.h"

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
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c78760
void Calendar::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c78770
void * Calendar::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c787b0
void * Calendar::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICalendar1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICalendar1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
Calendar::~Calendar() = default;
}
