#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept.hpp"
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
#include "au/GameEffects/Effects/PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2370010
const char * PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FREE_BUILDING_WHEN_SPECIALTY_DISTRICT_CONSTRUCTED_EXCEPT"; }

// Linux XP2 RVA 0x2370020
void PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2370030
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_District = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23700a0
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::Apply(GameEffects::PlayerReference object) {
    object->EditDistricts().ChangeFreeBuildingWhenSpecialtyDistrictConstructedExcept(m_District, 1);
    return true;
}

// Linux XP2 RVA 0x23700c0
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::Remove(GameEffects::PlayerReference object) {
    object->EditDistricts().ChangeFreeBuildingWhenSpecialtyDistrictConstructedExcept(m_District, -1);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept>> autoregPlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept;
}
