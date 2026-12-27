#include "GameEffects/Effects/AdjustUnitEnableWallAttackWholeGame.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitEnableWallAttackWholeGame.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d7bc0
const char * AdjustUnitEnableWallAttackWholeGame::GetTypeName() { return "EFFECT_ADJUST_UNIT_ENABLE_WALL_ATTACK_WHOLE_GAME"; }

// Linux XP2 RVA 0x23d7bd0
void AdjustUnitEnableWallAttackWholeGame::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d7be0
bool AdjustUnitEnableWallAttackWholeGame::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Enable = args.GetBooleanValue("Enable", false);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitEnableWallAttackWholeGame.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame>> autoregAdjustUnitEnableWallAttackWholeGame;
}
