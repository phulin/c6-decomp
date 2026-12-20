#include "GameEffects/Effects/AdjustUnitStrengthFromCulturalIdentity.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a98f0
const char * AdjustUnitStrengthFromCulturalIdentity::GetTypeName() { return "EFFECT_ADJUST_UNIT_STRENGTH_FROM_CITY_CULTURAL_IDENTITY"; }

// Linux XP2 RVA 0x23a9900
void AdjustUnitStrengthFromCulturalIdentity::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
