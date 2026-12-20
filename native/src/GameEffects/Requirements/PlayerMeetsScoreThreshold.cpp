#include "GameEffects/Requirements/PlayerMeetsScoreThreshold.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2387690
void PlayerMeetsScoreThreshold::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2387a60
void PlayerMeetsScoreThreshold::OnGameTurnIncremented() {
    Invalidate();
}

// Linux XP2 RVA 0x2387870
// Linux XP2 RVA 0x23878d0
PlayerMeetsScoreThreshold::~PlayerMeetsScoreThreshold() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2387680
const char* PlayerMeetsScoreThreshold::GetTypeName() {
    return "REQUIREMENT_PLAYER_MEETS_SCORE_THRESHOLD";
}

} // namespace GameEffects::Requirements
