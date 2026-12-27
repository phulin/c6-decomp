#include "String/BasicT.inl"
#include "GameCore/Definition/Unit_MODE.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Unit_MODE.cpp.h"











namespace GameCore::Definition {

// Linux XP2 RVA 0x221e490
void Unit_MODE::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231ed50
const char * Unit_MODE::GetTypeName() const {
    return m_UnitType.c_str();
}



} // namespace GameCore::Definition
