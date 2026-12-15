#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200780
void Improvement_ValidBuildUnit::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
}

// Linux XP2 RVA 0x22007a0
void Improvement_ValidBuildUnit::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
}

// Linux XP2 RVA 0x223c950
Improvement_ValidBuildUnit::Improvement_ValidBuildUnit() = default;

// Linux XP2 RVA 0x227d870
// Linux XP2 RVA 0x227d8a0
Improvement_ValidBuildUnit::~Improvement_ValidBuildUnit() = default;

// Linux XP2 RVA 0x231cb50
void Improvement_ValidBuildUnit::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2297f70
    [[nodiscard]] std::int32_t Improvement_ValidBuildUnit::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x223c9b0
    void Improvement_ValidBuildUnit::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22dfff0
    void Improvement_ValidBuildUnit::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x223c9c0
    void Improvement_ValidBuildUnit::SetIsConsumesCharge(bool consumesCharge) { m_ConsumesCharge = consumesCharge; }

    // Linux XP2 RVA 0x223c9d0
    void Improvement_ValidBuildUnit::SetIsValidRepairOnly(bool validRepairOnly) { m_ValidRepairOnly = validRepairOnly; }

    // Linux XP2 RVA 0x2298d80
    void Improvement_ValidBuildUnit::SetUnitReference(const Unit* unitReference) { m_UnitReference = unitReference; }

    // Linux XP2 RVA 0x21d6910
    [[nodiscard]] const Unit* Improvement_ValidBuildUnit::GetUnitReference() const { return m_UnitReference; }

    // Linux XP2 RVA 0x21d5ed0
    [[nodiscard]] bool Improvement_ValidBuildUnit::IsConsumesCharge() const { return m_ConsumesCharge; }

    // Linux XP2 RVA 0x2daa6f0
    [[nodiscard]] bool Improvement_ValidBuildUnit::IsValidRepairOnly() const { return m_ValidRepairOnly; }

}
