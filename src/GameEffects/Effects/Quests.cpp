#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/Effects/Quests.hpp"
#include "GameCore/Game/Eras.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a5a90
bool AdjustPlayerAlwaysAllowCommemorationQuestCount::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a5b10
bool AdjustPlayerAlwaysAllowCommemorationQuestCount::Apply(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    GameCore::Game::Eras::Edit().ChangePlayerAlwaysAllowedCommemorationQuestCount(player->GetID(), m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a5b50
bool AdjustPlayerAlwaysAllowCommemorationQuestCount::Remove(PlayerReference player) {
    if (!GameCore::Context::Globals::GetGame()) return false;
    GameCore::Game::Eras::Edit().ChangePlayerAlwaysAllowedCommemorationQuestCount(player->GetID(), -m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a5a70
const char* AdjustPlayerAlwaysAllowCommemorationQuestCount::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ALWAYS_ALLOW_COMMEMORATION_QUEST_COUNT"; }

// Linux XP2 RVA 0x23a5a80
void AdjustPlayerAlwaysAllowCommemorationQuestCount::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
