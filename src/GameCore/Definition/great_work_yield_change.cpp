#include "GameCore/Definition/great_work_yield_change.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fe280
void GreatWork_YieldChange::SetGreatWorkType(const char* greatWorkType) {
    m_GreatWorkType = greatWorkType ? greatWorkType : "";
}

// Linux XP2 RVA 0x21fe2a0
void GreatWork_YieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// Linux XP2 RVA 0x2239640
GreatWork_YieldChange::GreatWork_YieldChange() = default;

// Linux XP2 RVA 0x227d090
// Linux XP2 RVA 0x227d0c0
GreatWork_YieldChange::~GreatWork_YieldChange() = default;

// Linux XP2 RVA 0x231c850
void GreatWork_YieldChange::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
