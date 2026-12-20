#include "GameEffects/Effects/EnableBuildingFaithPurchase.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23694f0
const char * EnableBuildingFaithPurchase::GetTypeName() { return "EFFECT_ENABLE_BUILDING_FAITH_PURCHASE"; }

// Linux XP2 RVA 0x2369500
void EnableBuildingFaithPurchase::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
