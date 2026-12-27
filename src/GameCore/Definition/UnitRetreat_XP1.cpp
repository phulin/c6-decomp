#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/UnitRetreat_XP1.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/UnitRetreat_XP1.cpp.h"









namespace GameCore::Definition {

// Linux XP2 RVA 0x221df90
void UnitRetreat_XP1::SetBuildingType(const char * buildingType) {
    if (buildingType) m_BuildingType = buildingType;
    else m_BuildingType.Clear();
    m_BuildingTypeHash = buildingType ? GameCore::Utilities::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x221e010
void UnitRetreat_XP1::SetImprovementType(const char * improvementType) {
    if (improvementType) m_ImprovementType = improvementType;
    else m_ImprovementType.Clear();
    m_ImprovementTypeHash = improvementType ? GameCore::Utilities::MakeHash(improvementType) : 0;
}

// Linux XP2 RVA 0x221e090
void UnitRetreat_XP1::SetUnitRetreatType(const char * unitRetreatType) {
    if (unitRetreatType) {
        m_UnitRetreatType = unitRetreatType;
        m_UnitRetreatTypeHash = GameCore::Utilities::MakeHash(unitRetreatType);
    } else {
        m_UnitRetreatType.Empty();
        m_UnitRetreatTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221e0d0
void UnitRetreat_XP1::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}









} // namespace GameCore::Definition
