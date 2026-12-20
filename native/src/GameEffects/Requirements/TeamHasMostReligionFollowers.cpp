#include "GameEffects/Requirements/TeamHasMostReligionFollowers.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2394670
void TeamHasMostReligionFollowers::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2394b90
void TeamHasMostReligionFollowers::OnGameTurnStarted() { Invalidate(); }

} // namespace GameEffects::Requirements
