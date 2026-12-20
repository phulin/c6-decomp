#include "GameCore/Exports/UnitExperience.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/UnitExperience/Reflection/Variants1.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c93f60
UnitExperience::UnitExperience(GameCore::Unit::Experience * pkExperience)
    : m_pkExperience(pkExperience), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c94000
void UnitExperience::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c940d0
unsigned int UnitExperience::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c940e0
unsigned int UnitExperience::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
