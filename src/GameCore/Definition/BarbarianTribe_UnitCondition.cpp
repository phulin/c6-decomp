#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/BarbarianTribe_UnitCondition.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/BarbarianTribe_UnitCondition.cpp.h"















namespace GameCore::Definition {













} // namespace GameCore::Definition

namespace GameCore::Definition {

void BarbarianTribe_UnitCondition::SetReplacesUnitType(const char * replacesUnitType) {
    if (replacesUnitType) {
        m_ReplacesUnitType = replacesUnitType;
        m_ReplacesUnitTypeHash = GameCore::Utilities::MakeHash(replacesUnitType);
    } else {
        m_ReplacesUnitType.Clear();
        m_ReplacesUnitTypeHash = 0;
    }
}

} // namespace GameCore::Definition
