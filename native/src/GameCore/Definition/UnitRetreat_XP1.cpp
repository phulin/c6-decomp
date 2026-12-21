#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/UnitRetreat_XP1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2276d30
void GameCore::Definition::UnitRetreat_XP1::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2316a60
void GameCore::Definition::UnitRetreat_XP1::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x28e05a0
uint32 GameCore::Definition::UnitRetreat_XP1::GetUnitTypeHash() const {
    return m_UnitTypeHash;
}

// Linux XP2 RVA 0x28e13b0
uint32 GameCore::Definition::UnitRetreat_XP1::GetBuildingTypeHash() const {
    return m_BuildingTypeHash;
}

// Linux XP2 RVA 0x28e1410
uint32 GameCore::Definition::UnitRetreat_XP1::GetImprovementTypeHash() const {
    return m_ImprovementTypeHash;
}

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

// Linux XP2 RVA 0x231f200
void UnitRetreat_XP1::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x28e1360
const char * UnitRetreat_XP1::GetBuildingType() const { return m_BuildingType.IsValid() ? m_BuildingType.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x28e13c0
const char * UnitRetreat_XP1::GetImprovementType() const { return m_ImprovementType.IsValid() ? m_ImprovementType.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2276ca0
UnitRetreat_XP1::UnitRetreat_XP1() = default;

// Linux XP2 RVA 0x22819e0
// Linux XP2 RVA 0x2281a20
UnitRetreat_XP1::~UnitRetreat_XP1() = default;

} // namespace GameCore::Definition
