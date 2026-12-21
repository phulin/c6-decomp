#include "String/BasicT.inl"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Unit.hpp"

// Linux XP2 RVA 0x21d5ed0
bool GameCore::Definition::Improvement_ValidBuildUnit::IsConsumesCharge() const {
    return m_ConsumesCharge;
}

// Linux XP2 RVA 0x223c9b0
void GameCore::Definition::Improvement_ValidBuildUnit::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x223c9c0
void GameCore::Definition::Improvement_ValidBuildUnit::SetIsConsumesCharge(bool consumesCharge) {
    this->m_ConsumesCharge = consumesCharge;
}

// Linux XP2 RVA 0x223c9d0
void GameCore::Definition::Improvement_ValidBuildUnit::SetIsValidRepairOnly(bool validRepairOnly) {
    this->m_ValidRepairOnly = validRepairOnly;
}

// Linux XP2 RVA 0x2297f70
int32 GameCore::Definition::Improvement_ValidBuildUnit::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22dfff0
void GameCore::Definition::Improvement_ValidBuildUnit::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2daa6f0
bool GameCore::Definition::Improvement_ValidBuildUnit::IsValidRepairOnly() const {
    return m_ValidRepairOnly;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d6910
const GameCore::Definition::Unit * Improvement_ValidBuildUnit::GetUnitReference() const { return m_UnitReference; }

// Linux XP2 RVA 0x2200780
void Improvement_ValidBuildUnit::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}

// Linux XP2 RVA 0x22007a0
void Improvement_ValidBuildUnit::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
    } else {
        m_UnitType.Empty();
    }
}

// Linux XP2 RVA 0x2298d80
void Improvement_ValidBuildUnit::SetUnitReference(const GameCore::Definition::Unit * unitReference) { m_UnitReference = unitReference; }

// Linux XP2 RVA 0x231cb50
void Improvement_ValidBuildUnit::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x223c950
Improvement_ValidBuildUnit::Improvement_ValidBuildUnit() = default;

// Linux XP2 RVA 0x227d870
// Linux XP2 RVA 0x227d8a0
Improvement_ValidBuildUnit::~Improvement_ValidBuildUnit() = default;

} // namespace GameCore::Definition
