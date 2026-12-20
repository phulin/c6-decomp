#include "GameEffects/Effects/AdjustCityResourceHarvestBonus.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a39a0
const char * AdjustCityResourceHarvestBonus::GetTypeName() { return "EFFECT_ADJUST_CITY_RESOURCE_HARVEST_BONUS"; }

// Linux XP2 RVA 0x23a39b0
void AdjustCityResourceHarvestBonus::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
