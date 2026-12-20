#include "GameEffects/Requirements/PlayerHasImprovement.hpp"
#include "GameEffects/ImprovementReference.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2383190
void PlayerHasImprovement::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2383420
// Linux XP2 RVA 0x23834f0
PlayerHasImprovement::~PlayerHasImprovement() {
    m_ImprovementConstructedEventHandle.Unsubscribe();
    m_ImprovementDestroyedEventHandle.Unsubscribe();
    m_ImprovementPillagedEventHandle.Unsubscribe();
    m_ImprovementRepairedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2383180
const char* PlayerHasImprovement::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_IMPROVEMENT";
}

} // namespace GameEffects::Requirements
