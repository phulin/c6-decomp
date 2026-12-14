#include "GameCore/Definition/UnitRetreat_XP1.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221df90
void UnitRetreat_XP1::SetBuildingType(const char* buildingType) {
    if (buildingType) m_BuildingType = buildingType;
    else m_BuildingType.reset();
    m_BuildingTypeHash = buildingType ? GameCore::Utilities::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x221e010
void UnitRetreat_XP1::SetImprovementType(const char* improvementType) {
    if (improvementType) m_ImprovementType = improvementType;
    else m_ImprovementType.reset();
    m_ImprovementTypeHash = improvementType ? GameCore::Utilities::MakeHash(improvementType) : 0;
}

// Linux XP2 RVA 0x221e090
void UnitRetreat_XP1::SetUnitRetreatType(const char* unitRetreatType) {
    m_UnitRetreatType = unitRetreatType ? unitRetreatType : "";
    m_UnitRetreatTypeHash = unitRetreatType ? GameCore::Utilities::MakeHash(unitRetreatType) : 0;
}

// Linux XP2 RVA 0x221e0d0
void UnitRetreat_XP1::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
    m_UnitTypeHash = unitType ? GameCore::Utilities::MakeHash(unitType) : 0;
}

// Linux XP2 RVA 0x2276ca0
UnitRetreat_XP1::UnitRetreat_XP1() = default;

// Linux XP2 RVA 0x22819e0
// Linux XP2 RVA 0x2281a20
UnitRetreat_XP1::~UnitRetreat_XP1() = default;

// Linux XP2 RVA 0x231f200
void UnitRetreat_XP1::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
