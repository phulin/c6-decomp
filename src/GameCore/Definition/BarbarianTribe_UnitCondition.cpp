#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/BarbarianTribe_UnitCondition.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/BarbarianTribe_UnitCondition.cpp.h"















namespace GameCore::Definition {

// Linux XP2 RVA 0x21eacd0
void BarbarianTribe_UnitCondition::SetReplacesUnitType(const char * replacesUnitType) {
    if (replacesUnitType) m_ReplacesUnitType = replacesUnitType;
    else m_ReplacesUnitType.Clear();
    m_ReplacesUnitTypeHash = replacesUnitType ? GameCore::Utilities::MakeHash(replacesUnitType) : 0;
}

// Linux XP2 RVA 0x21ead50
void BarbarianTribe_UnitCondition::SetTribeType(const char * tribeType) {
    if (tribeType) {
        m_TribeType = tribeType;
        m_TribeTypeHash = GameCore::Utilities::MakeHash(tribeType);
    } else {
        m_TribeType.Empty();
        m_TribeTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ead90
void BarbarianTribe_UnitCondition::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}







} // namespace GameCore::Definition
