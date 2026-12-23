#include "FAutoVariableAccess.inl"
#include "Types/Vector.inl"
#include "GameCore/Player/Units.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ba5e90
void Units::AddEmbarkUnitPass(UnitTypes eUnit) {
    if (eUnit != UnitTypes(-1)) m_aUnitEmbarkationPass.edit().push_back(eUnit);
}

// Linux XP2 RVA 0x2ba5ec0
void Units::RemoveEmbarkUnitPass(UnitTypes eUnit) {
    if (eUnit == UnitTypes(-1)) return;
    ::Types::Vector<UnitTypes, ::Types::LinearAlloc::Default<1, 0>> kept;
    bool removed = false;
    for (auto unit : m_aUnitEmbarkationPass.get()) {
        if (!removed && unit == eUnit) removed = true;
        else kept.push_back(unit);
    }
    m_aUnitEmbarkationPass.edit() = kept;
}

// Linux XP2 RVA 0x2ba5830
bool Units::FindFreePass(UnitTypes eUnit) const {
    const auto& entries = m_aUnitFreePass.get();
    for (auto it = entries.begin(); it != entries.end(); ++it) {
        if (*it == eUnit) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2ba5890
void Units::RemoveFreePass(UnitTypes eUnit) {
    ::Types::Vector<UnitTypes, ::Types::LinearAlloc::Default<1, 0> > remaining;
    const auto& current = m_aUnitFreePass.get();
    auto it = current.begin();
    for (; it != current.end(); ++it) {
        const UnitTypes currentUnit = *it;
        if (currentUnit != eUnit) remaining.push_back(currentUnit);
    }
    m_aUnitFreePass.edit() = remaining;
    SetCanEverTrain();
}

// Linux XP2 RVA 0x2ba5e40
bool Units::HasEmbarkUnitPass(UnitTypes eUnit) const {
    for (auto type : m_aUnitEmbarkationPass.get()) {
        if (type == eUnit) return true;
    }
    return false;
}

} // namespace GameCore::Player
