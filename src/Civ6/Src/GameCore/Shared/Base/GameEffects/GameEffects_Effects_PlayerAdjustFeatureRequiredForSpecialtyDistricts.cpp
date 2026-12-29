#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerAdjustFeatureRequiredForSpecialtyDistricts.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/PlayerAdjustFeatureRequiredForSpecialtyDistricts.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236fe90
const char * PlayerAdjustFeatureRequiredForSpecialtyDistricts::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FEAUTE_REQUIRED_FOR_SPECIALTY_DISTRICTS"; }

// Linux XP2 RVA 0x236fea0
void PlayerAdjustFeatureRequiredForSpecialtyDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("FeatureType")
        .ArgumentType(::GameEffects::ArgumentTypes::DATABASE)
        .DatabaseKind("KIND_FEATURE")
        .IsRequired();
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236fee0
bool PlayerAdjustFeatureRequiredForSpecialtyDistricts::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eFeatureType = GameCore::FeatureTypes(
        args.GetDefinitionIndex("FeatureType", GameCore::Definitions::GetFeatureDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x236ff50
bool PlayerAdjustFeatureRequiredForSpecialtyDistricts::Apply(GameEffects::PlayerReference object) {
    object->EditDistricts().AddFeatureRequiredForSpecialtyDistricts(m_eFeatureType);
    return true;
}

// Linux XP2 RVA 0x236ff70
bool PlayerAdjustFeatureRequiredForSpecialtyDistricts::Remove(GameEffects::PlayerReference object) {
    object->EditDistricts().RemoveFeatureRequiredForSpecialtyDistricts(m_eFeatureType);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts>> autoregPlayerAdjustFeatureRequiredForSpecialtyDistricts;
}
