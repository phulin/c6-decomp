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

// Linux XP2 RVA 0x2ba5e40
bool Units::HasEmbarkUnitPass(UnitTypes eUnit) const {
    for (auto type : m_aUnitEmbarkationPass.get()) {
        if (type == eUnit) return true;
    }
    return false;
}

} // namespace GameCore::Player
