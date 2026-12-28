#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/UnitGreatPerson.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/UnitGreatPerson/Reflection/Variants1.hpp"
#include "au/GameCore/Exports/UnitGreatPerson.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c94120
UnitGreatPerson::UnitGreatPerson(GameCore::Unit::GreatPerson * pkGreatPerson)
    : m_pkGreatPerson(pkGreatPerson), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c941c0
void UnitGreatPerson::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c94250
unsigned int UnitGreatPerson::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c94260
unsigned int UnitGreatPerson::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c94100
void UnitGreatPerson::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c94110
void * UnitGreatPerson::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c94160
void * UnitGreatPerson::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IUnitGreatPerson1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IUnitGreatPerson1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
UnitGreatPerson::~UnitGreatPerson() = default;
}
