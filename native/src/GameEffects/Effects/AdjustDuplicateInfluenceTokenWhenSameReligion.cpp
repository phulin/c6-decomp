#include "GameEffects/Effects/AdjustDuplicateInfluenceTokenWhenSameReligion.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a4f60
const char * AdjustDuplicateInfluenceTokenWhenSameReligion::GetTypeName() { return "EFFECT_ADJUST_DUPLICATE_INFLUENCE_TOKEN_WHEN_SAME_RELIGION"; }

// Linux XP2 RVA 0x23a4f70
void AdjustDuplicateInfluenceTokenWhenSameReligion::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
