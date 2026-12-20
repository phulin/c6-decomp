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

} // namespace GameEffects::Requirements
