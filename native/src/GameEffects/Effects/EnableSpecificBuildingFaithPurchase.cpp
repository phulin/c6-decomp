#include "GameEffects/Effects/EnableSpecificBuildingFaithPurchase.hpp"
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

// Linux XP2 RVA 0x23695d0
const char * EnableSpecificBuildingFaithPurchase::GetTypeName() { return "EFFECT_ENABLE_SPECIFIC_BUILDING_FAITH_PURCHASE"; }

// Linux XP2 RVA 0x23695e0
void EnableSpecificBuildingFaithPurchase::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
