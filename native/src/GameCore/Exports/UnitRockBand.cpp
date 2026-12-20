#include "GameCore/Exports/UnitRockBand.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/UnitRockBand/Reflection/Variants1.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c943f0
UnitRockBand::UnitRockBand(GameCore::Unit::RockBand * pkRockBand)
    : m_pkRockBand(pkRockBand), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c94490
void UnitRockBand::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c94530
unsigned int UnitRockBand::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c94540
unsigned int UnitRockBand::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
