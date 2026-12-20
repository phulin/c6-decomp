#include "GameEffects/Effects/AdjustDuplicateInfluenceTokenWhenRivalGovernment.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234b320
const char * AdjustDuplicateInfluenceTokenWhenRivalGovernment::GetTypeName() { return "EFFECT_ADJUST_DUPLICATE_INFLUENCE_TOKEN_WHEN_RIVAL_GOVERNMENT"; }

// Linux XP2 RVA 0x234b330
void AdjustDuplicateInfluenceTokenWhenRivalGovernment::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
