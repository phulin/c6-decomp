#include "GameEffects/Requirements/TeamHasAncientRivalsVictory.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23922b0
void TeamHasAncientRivalsVictory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23932a0
void TeamHasAncientRivalsVictory::OnGameTurnStarted() { Invalidate(); }

// Linux XP2 RVA 0x2392d40
// Linux XP2 RVA 0x2392da0
TeamHasAncientRivalsVictory::~TeamHasAncientRivalsVictory() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23922a0
const char* TeamHasAncientRivalsVictory::GetTypeName() {
    return "REQUIREMENT_TEAM_HAS_ANCIENT_RIVALS_VICTORY";
}

} // namespace GameEffects::Requirements
