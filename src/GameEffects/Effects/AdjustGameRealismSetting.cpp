#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustGameRealismSetting.hpp"
#include "GameCore/Definition/RealismSetting.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustGameRealismSetting.cpp.h"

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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustGameRealismSetting.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameRealismSetting>> autoregAdjustGameRealismSetting;
}
