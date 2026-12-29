#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_UnitCondition.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/BarbarianTribe_UnitCondition.cpp.h"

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
