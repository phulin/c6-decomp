#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustNeutralizeIndefinitely.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNeutralizeIndefinitely>> autoregAdjustNeutralizeIndefinitely;
}
