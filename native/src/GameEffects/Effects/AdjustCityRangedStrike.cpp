#include "GameEffects/Effects/AdjustCityRangedStrike.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23478a0
const char * AdjustCityRangedStrike::GetTypeName() { return "EFFECT_ADJUST_CITY_RANGED_STRIKE"; }

// Linux XP2 RVA 0x23478b0
void AdjustCityRangedStrike::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
