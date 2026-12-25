#include "Types/Vector.inl"
#include "GameCore/AI/UnitInfo.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/ArmyKnowledge.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1ffd7c0
AutoVariableString ArmyKnowledge::toString() const {
    AutoVariableString text;
    int unitType = 0;
    for (auto units = m_armySize.begin(), end = m_armySize.end(); units != end; ++units) {
        text.append_sprintf("Unit %d (%d), ", unitType, units->size());
        for (auto unit = units->begin(), last = units->end(); unit != last; ++unit) {
            text.append_sprintf("ID %d, Last seen %d turns at %d %d, damage %d, Formation %d, region %d area %d, ",
                unit->UnitId, unit->TurnsSinceObservation, unit->Location.x, unit->Location.y,
                unit->KnownDamage, unit->MilitaryFormation, unit->RegionId, unit->AreaId);
        }
        ++unitType;
    }
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x1ffd770
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::ArmyKnowledge & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
