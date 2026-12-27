#include "GameEffects/Effects/AdjustDisableHealing.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustDisableHealing.cpp.h"

// Linux XP2 RVA 0x23a4720
bool GameEffects::Effects::AdjustDisableHealing::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a45e0
const char * AdjustDisableHealing::GetTypeName() { return "EFFECT_ADJUST_DISABLE_HEALING"; }

// Linux XP2 RVA 0x23a45f0
void AdjustDisableHealing::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a4600
bool AdjustDisableHealing::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bDisable = args.GetBooleanValue("Disable", false);
    m_bForeign = args.GetBooleanValue("Foreign", false);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustDisableHealing.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableHealing>> autoregAdjustDisableHealing;
}
