#include "GameEffects/Effects/AdjustCitiesUrbanDefenses.hpp"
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

// Linux XP2 RVA 0x23458e0
const char * AdjustCitiesUrbanDefenses::GetTypeName() { return "EFFECT_ADJUST_CITIES_HAS_URBAN_DEFENSES"; }

// Linux XP2 RVA 0x23458f0
void AdjustCitiesUrbanDefenses::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
