#include "GameEffects/Effects/AdjustYieldByNumberOfResources.hpp"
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

// Linux XP2 RVA 0x235cdb0
const char * AdjustYieldByNumberOfResources::GetTypeName() { return "EFFECT_ADJUST_YIELD_BY_NUMBER_OF_RESOURCES"; }

// Linux XP2 RVA 0x235cdc0
void AdjustYieldByNumberOfResources::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
