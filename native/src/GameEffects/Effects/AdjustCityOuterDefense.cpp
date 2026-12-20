#include "GameEffects/Effects/AdjustCityOuterDefense.hpp"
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

// Linux XP2 RVA 0x2347250
const char * AdjustCityOuterDefense::GetTypeName() { return "EFFECT_ADJUST_CITY_OUTER_DEFENSE"; }

// Linux XP2 RVA 0x2347260
void AdjustCityOuterDefense::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
