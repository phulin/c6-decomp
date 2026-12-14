#include "GameCore/Definition/improvement_yield_change.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201050
void Improvement_YieldChange::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
}

// Linux XP2 RVA 0x2201070
void Improvement_YieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// Linux XP2 RVA 0x223d630
Improvement_YieldChange::Improvement_YieldChange() = default;

// Linux XP2 RVA 0x227da20
// Linux XP2 RVA 0x227da50
Improvement_YieldChange::~Improvement_YieldChange() = default;

// Linux XP2 RVA 0x231cbf0
void Improvement_YieldChange::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
