#include "GameEffects/Effects/AdjustPlayerValidUnitBuild.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2352300
const char * AdjustPlayerValidUnitBuild::GetTypeName() { return "EFFECT_ADJUST_PLAYER_VALID_UNIT_BUILD"; }

// Linux XP2 RVA 0x2352310
void AdjustPlayerValidUnitBuild::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
