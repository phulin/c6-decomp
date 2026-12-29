#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity>> autoregPlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity;
}
