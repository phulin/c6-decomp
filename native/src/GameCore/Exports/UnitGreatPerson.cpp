#include "GameCore/Exports/UnitGreatPerson.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/UnitGreatPerson/Reflection/Variants1.hpp"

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
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
