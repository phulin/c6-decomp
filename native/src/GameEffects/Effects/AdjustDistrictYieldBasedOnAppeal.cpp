#include "GameEffects/Effects/AdjustDistrictYieldBasedOnAppeal.hpp"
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

// Linux XP2 RVA 0x23a4c20
const char * AdjustDistrictYieldBasedOnAppeal::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_YIELD_BASED_ON_APPEAL"; }

// Linux XP2 RVA 0x23a4c30
void AdjustDistrictYieldBasedOnAppeal::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
