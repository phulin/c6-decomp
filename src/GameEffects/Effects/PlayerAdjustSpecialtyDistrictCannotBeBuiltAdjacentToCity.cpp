#include "GameEffects/Effects/PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23700e0
const char * PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SPECIALTY_DISTRICT_CANNOT_BE_BUILT_ADJACENT_TO_CITY"; }

// Linux XP2 RVA 0x23700f0
void PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2370100
bool PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    return true;
}

// Linux XP2 RVA 0x2370120
bool PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::Apply(GameEffects::PlayerReference object) {
    for (const auto * district : GameCore::Definitions::GetDistrictDefinitions()) {
        if (district) {
            const auto districtType = GameCore::DistrictTypes(district->GetCollectionIndex());
            if (GameCore::Rules::Economic::Get().IsSpecialtyDistrict(districtType))
                object->EditDistricts().AddDistrictCannotBeBuiltAdjacentToCity(districtType);
        }
    }
    return true;
}

// Linux XP2 RVA 0x23701a0
bool PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::Remove(GameEffects::PlayerReference object) {
    for (const auto * district : GameCore::Definitions::GetDistrictDefinitions()) {
        if (district) {
            const auto districtType = GameCore::DistrictTypes(district->GetCollectionIndex());
            if (GameCore::Rules::Economic::Get().IsSpecialtyDistrict(districtType))
                object->EditDistricts().RemoveDistrictCannotBeBuiltAdjacentToCity(districtType);
        }
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity>> autoregPlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity;
}
