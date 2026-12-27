#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitRaiding.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitRaiding.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235ae40
const char * AdjustUnitRaiding::GetTypeName() { return "EFFECT_ADJUST_UNIT_RAIDING"; }

// Linux XP2 RVA 0x235ae50
void AdjustUnitRaiding::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235ae60
bool AdjustUnitRaiding::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bCanRaid = args.GetBooleanValue("CanRaid", false);
    m_iRaidBonus = args.GetNumericValue("Bonus", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitRaiding.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRaiding>> autoregAdjustUnitRaiding;
}
