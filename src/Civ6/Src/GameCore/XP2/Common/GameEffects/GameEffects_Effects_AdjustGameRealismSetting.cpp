#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustGameRealismSetting.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/RandomEvents.auto.inl"

#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RealismSetting.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RealismSetting.parts/RealismSetting.auto.inl"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d04a0
const char * AdjustGameRealismSetting::GetTypeName() { return "EFFECT_ADJUST_GAME_REALISM_SETTING"; }

// Linux XP2 RVA 0x23d04b0
void AdjustGameRealismSetting::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d04c0
bool AdjustGameRealismSetting::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_Setting = int(args.GetDefinitionHash("RealismSettingType", GameCore::Definitions::GetRealismSettingDefinitions(), UINT64_MAX));
    return true;
}

// Linux XP2 RVA 0x23d0550
bool AdjustGameRealismSetting::Remove(GameEffects::GameReference object) { return false; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameRealismSetting>> autoregAdjustGameRealismSetting;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d0530
bool AdjustGameRealismSetting::Apply(GameEffects::GameReference object) {
    GameCore::Game::RandomEvents::Edit().SetRealism(GameCore::RealismSettingTypes(m_Setting));
    return true;
}

} // namespace GameEffects::Effects
