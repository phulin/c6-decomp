#include "GameEffects/Effects/AdjustDistrictYieldChange.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234afc0
const char * AdjustDistrictYieldChange::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_YIELD_CHANGE"; }

// Linux XP2 RVA 0x234afd0
void AdjustDistrictYieldChange::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
