#include "GameEffects/Effects/AdjustUnitFightWhileEmbarked.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitFightWhileEmbarked.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d7e50
const char * AdjustUnitFightWhileEmbarked::GetTypeName() { return "EFFECT_ADJUST_UNIT_FIGHT_WHILE_EMBARKED"; }

// Linux XP2 RVA 0x23d7e60
void AdjustUnitFightWhileEmbarked::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d7e70
bool AdjustUnitFightWhileEmbarked::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bCanFight = args.GetBooleanValue("CanFight", false);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitFightWhileEmbarked.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFightWhileEmbarked>> autoregAdjustUnitFightWhileEmbarked;
}
