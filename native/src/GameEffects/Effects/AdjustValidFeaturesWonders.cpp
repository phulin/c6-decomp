#include "GameEffects/Effects/AdjustValidFeaturesWonders.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235c370
const char * AdjustValidFeaturesWonders::GetTypeName() { return "EFFECT_ADJUST_VALID_FEATURES_WONDERS"; }

// Linux XP2 RVA 0x235c380
void AdjustValidFeaturesWonders::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
