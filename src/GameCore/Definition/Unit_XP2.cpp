#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Unit_XP2.cpp.h"








































namespace GameCore::Definition {

// Linux XP2 RVA 0x221e960
void Unit_XP2::SetResourceMaintenanceType(const char * resourceMaintenanceType) {
    if (resourceMaintenanceType) m_ResourceMaintenanceType = resourceMaintenanceType;
    else m_ResourceMaintenanceType.Clear();
    m_ResourceMaintenanceTypeHash = resourceMaintenanceType ? GameCore::Utilities::MakeHash(resourceMaintenanceType) : 0;
}

// Linux XP2 RVA 0x221e9e0
void Unit_XP2::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231ee40
const char * Unit_XP2::GetTypeName() const {
    return m_UnitType.c_str();
}







} // namespace GameCore::Definition
