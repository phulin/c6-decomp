#include "GameCore/Definition/unit_retreat_xp1.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221df90
void UnitRetreat_XP1::SetBuildingType(const char* buildingType) {
    if (buildingType) m_BuildingType = buildingType;
    else m_BuildingType.reset();
    m_BuildingTypeHash = buildingType ? c6::initialization::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x221e010
void UnitRetreat_XP1::SetImprovementType(const char* improvementType) {
    if (improvementType) m_ImprovementType = improvementType;
    else m_ImprovementType.reset();
    m_ImprovementTypeHash = improvementType ? c6::initialization::MakeHash(improvementType) : 0;
}

// Linux XP2 RVA 0x221e090
void UnitRetreat_XP1::SetUnitRetreatType(const char* unitRetreatType) {
    m_UnitRetreatType = unitRetreatType ? unitRetreatType : "";
    m_UnitRetreatTypeHash = unitRetreatType ? c6::initialization::MakeHash(unitRetreatType) : 0;
}

// Linux XP2 RVA 0x221e0d0
void UnitRetreat_XP1::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
    m_UnitTypeHash = unitType ? c6::initialization::MakeHash(unitType) : 0;
}

// Linux XP2 RVA 0x2276ca0
UnitRetreat_XP1::UnitRetreat_XP1() = default;

// Linux XP2 RVA 0x22819e0
// Linux XP2 RVA 0x2281a20
UnitRetreat_XP1::~UnitRetreat_XP1() = default;

// Linux XP2 RVA 0x231f200
void UnitRetreat_XP1::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
