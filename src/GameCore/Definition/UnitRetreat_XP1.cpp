#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/UnitRetreat_XP1.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/UnitRetreat_XP1.cpp.h"









namespace GameCore::Definition {

















} // namespace GameCore::Definition

namespace GameCore::Definition {

void UnitRetreat_XP1::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
        m_BuildingTypeHash = GameCore::Utilities::MakeHash(buildingType);
    } else {
        m_BuildingType.Clear();
        m_BuildingTypeHash = 0;
    }
}

} // namespace GameCore::Definition

namespace GameCore::Definition {

void UnitRetreat_XP1::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
        m_ImprovementTypeHash = GameCore::Utilities::MakeHash(improvementType);
    } else {
        m_ImprovementType.Clear();
        m_ImprovementTypeHash = 0;
    }
}

} // namespace GameCore::Definition
