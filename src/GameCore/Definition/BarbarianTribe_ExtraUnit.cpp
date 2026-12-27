#include "String/BasicT.inl"
#include "GameCore/Definition/BarbarianTribe_ExtraUnit.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/BarbarianTribe_ExtraUnit.cpp.h"











namespace GameCore::Definition {

// Linux XP2 RVA 0x21ea630
void BarbarianTribe_ExtraUnit::SetTribeType(const char * tribeType) {
    if (tribeType) {
        m_TribeType = tribeType;
        m_TribeTypeHash = GameCore::Utilities::MakeHash(tribeType);
    } else {
        m_TribeType.Empty();
        m_TribeTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ea670
void BarbarianTribe_ExtraUnit::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}







} // namespace GameCore::Definition
