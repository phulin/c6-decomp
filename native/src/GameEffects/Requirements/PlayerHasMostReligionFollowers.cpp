#include "GameEffects/Requirements/PlayerHasMostReligionFollowers.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2384100
void PlayerHasMostReligionFollowers::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23844d0
void PlayerHasMostReligionFollowers::OnGameTurnStarted() { Invalidate(); }

// Linux XP2 RVA 0x23843d0
// Linux XP2 RVA 0x2384440
PlayerHasMostReligionFollowers::~PlayerHasMostReligionFollowers() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23840f0
const char* PlayerHasMostReligionFollowers::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_MOST_RELIGION_FOLLOWERS";
}

} // namespace GameEffects::Requirements
