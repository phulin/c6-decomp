#include "GameEffects/Effects/AdjustNeutralizeIndefinitely.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include "GameCore/Player/Governors.hpp"
#include "GameCore/Game/Initialization.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a5600
const char* AdjustNeutralizeIndefinitely::GetTypeName() { return "EFFECT_ADJUST_NEUTRALIZE_INDEFINITELY"; }

// Linux XP2 RVA 0x23a5610
void AdjustNeutralizeIndefinitely::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a5620
bool AdjustNeutralizeIndefinitely::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bNeutralizedIndefinitely = args.GetBooleanValue("Neutralize", false);
    return true;
}

// Linux XP2 RVA 0x23a5680
bool AdjustNeutralizeIndefinitely::Apply(PlayerReference player) {
    auto* governors = GameCore::Player::Governors::Edit(*player->game->components->ActiveManager(), player->GetID());
    if (m_bNeutralizedIndefinitely) {
        governors->NeutralizeGovernor(nullptr, -1);
        governors->ChangeNeutralizedIndefinitely(1);
    }
    return true;
}

// Linux XP2 RVA 0x23a56d0
bool AdjustNeutralizeIndefinitely::Remove(PlayerReference player) {
    auto* governors = GameCore::Player::Governors::Edit(*player->game->components->ActiveManager(), player->GetID());
    if (m_bNeutralizedIndefinitely) governors->ChangeNeutralizedIndefinitely(-1);
    return true;
}

} // namespace GameEffects::Effects
