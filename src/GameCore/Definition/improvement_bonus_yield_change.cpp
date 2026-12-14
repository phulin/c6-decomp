#include "GameCore/Definition/improvement_bonus_yield_change.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ffd70
void Improvement_BonusYieldChange::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
}

// Linux XP2 RVA 0x21ffd90
void Improvement_BonusYieldChange::SetPrereqCivic(const char* prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.reset();
}

// Linux XP2 RVA 0x21ffdf0
void Improvement_BonusYieldChange::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x21ffe50
void Improvement_BonusYieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// Linux XP2 RVA 0x223b920
Improvement_BonusYieldChange::Improvement_BonusYieldChange() = default;

// Linux XP2 RVA 0x227d670
// Linux XP2 RVA 0x227d6b0
Improvement_BonusYieldChange::~Improvement_BonusYieldChange() = default;

// Linux XP2 RVA 0x231ca70
void Improvement_BonusYieldChange::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
