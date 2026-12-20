#include "GameEffects/Effects/AdjustLoyaltyFromGreatWorksCitizenModifier.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d1ce0
const char * AdjustLoyaltyFromGreatWorksCitizenModifier::GetTypeName() { return "EFFECT_ADJUST_LOYALTY_FROM_GREAT_WORKS_CITIZENS"; }

// Linux XP2 RVA 0x23d1cf0
void AdjustLoyaltyFromGreatWorksCitizenModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
