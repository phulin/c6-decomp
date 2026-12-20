#include "GameEffects/Requirements/TeamHasMostPromotionClass.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2393b80
void TeamHasMostPromotionClass::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2394600
void TeamHasMostPromotionClass::OnGameTurnStarted() { Invalidate(); }

} // namespace GameEffects::Requirements
