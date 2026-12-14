#include "GameCore/Definition/improvement_valid_build_unit.hpp"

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
