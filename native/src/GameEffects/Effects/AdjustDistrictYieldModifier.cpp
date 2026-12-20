#include "GameEffects/Effects/AdjustDistrictYieldModifier.hpp"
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

// Linux XP2 RVA 0x234b0e0
const char * AdjustDistrictYieldModifier::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_YIELD_MODIFIER"; }

// Linux XP2 RVA 0x234b0f0
void AdjustDistrictYieldModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
