#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236ff90
const char * PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FREE_BUILDING_WHEN_SPECIALTY_DISTRICT_CONSTRUCTED"; }

// Linux XP2 RVA 0x236ffa0
void PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236ffb0
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    return true;
}

// Linux XP2 RVA 0x236ffd0
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::Apply(GameEffects::PlayerReference object) {
    object->EditDistricts().AddFreeBuildingWhenSpecialtyDistrictConstructed();
    return true;
}

// Linux XP2 RVA 0x236fff0
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::Remove(GameEffects::PlayerReference object) {
    object->EditDistricts().RemoveFreeBuildingWhenSpecialtyDistrictConstructed();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed>> autoregPlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed;
}
