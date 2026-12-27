#include "GameEffects/Effects/AdjustNeutralizeIndefinitely.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustNeutralizeIndefinitely.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a5600
const char * AdjustNeutralizeIndefinitely::GetTypeName() { return "EFFECT_ADJUST_NEUTRALIZE_INDEFINITELY"; }

// Linux XP2 RVA 0x23a5610
void AdjustNeutralizeIndefinitely::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a5620
bool AdjustNeutralizeIndefinitely::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bNeutralizedIndefinitely = args.GetBooleanValue("Neutralize", false);
    return true;
}

// Linux XP2 RVA 0x23a5680
bool AdjustNeutralizeIndefinitely::Apply(GameEffects::PlayerReference player) {
    GameCore::Player::Governors & governors = GameCore::Player::Governors::Edit(player->GetID());
    if (m_bNeutralizedIndefinitely) {
        governors.NeutralizeGovernor(nullptr, -1);
        governors.ChangeNeutralizedIndefinitely(1);
    }
    return true;
}

// Linux XP2 RVA 0x23a56d0
bool AdjustNeutralizeIndefinitely::Remove(GameEffects::PlayerReference player) {
    GameCore::Player::Governors & governors = GameCore::Player::Governors::Edit(player->GetID());
    if (m_bNeutralizedIndefinitely) {
        governors.ChangeNeutralizedIndefinitely(-1);
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustNeutralizeIndefinitely.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNeutralizeIndefinitely>> autoregAdjustNeutralizeIndefinitely;
}
