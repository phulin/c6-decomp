#include "GameEffects/Requirements/PlayerNukeLover.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/Relation.hpp"
#include "GameCore/Player/Diplomacy.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2388290
const char* PlayerNukeLover::GetTypeName() { return "REQUIREMENT_PLAYER_NUKE_LOVER"; }

// Linux XP2 RVA 0x23882a0
void PlayerNukeLover::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23882b0
bool PlayerNukeLover::OnInitialize(const RequirementParameters& parameters) {
    const ArgumentProcessor args(parameters);
    m_iUsedNukeValue = ArgumentNumeric::AsInt(args.GetNumericValue("UsedNukeValue", 256));
    m_iBuiltNukeValue = ArgumentNumeric::AsInt(args.GetNumericValue("BuiltNukeValue", 256));
    m_iTotalScoreThreshold = ArgumentNumeric::AsInt(args.GetNumericValue("TotalScoreThreshold", 0));
    m_bBelowThreshold = args.GetBooleanValue("BelowThreshold", false);
    auto* game = Simulation::Requirements::RelationGame(GetContext());
    m_OnTurnStartedHandle.Unsubscribe();
    m_OnTurnStartedHandle = parameters.GameEffects.GetSignals().player_turn_start.SubscribeHandle(
        // Linux XP2 RVA 0x2404d00
        [this, game](int id) { OnTurnStarted(Simulation::Requirements::SignalPlayer(game, id)); });
    return true;
}

// Linux XP2 RVA 0x23884c0
// Linux XP2 RVA 0x2388520
PlayerNukeLover::~PlayerNukeLover() {
    m_OnTurnStartedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2388540
RequirementState PlayerNukeLover::Test() {
    const auto* context = Simulation::Requirements::RelationPlayer(GetContext());
    const auto* subject = Simulation::Requirements::RelationPlayer(GetSubject());
    if (!context || !subject || context->GetID() == subject->GetID()) return RequirementState::NotMet;
    auto* game = Simulation::Requirements::RelationGame(GetContext());
    if (!game || !context->GetStats()) return RequirementState::NotMet;
    unsigned used = 0;
    for (int id = 0; id < 64; ++id) {
        const auto* victim = game->EditValidPlayer(id);
        if (!victim) continue;
        const auto* diplomacy = victim->GetDiplomacy();
        if (!diplomacy) return RequirementState::NotMet;
        used += diplomacy->NukesUsedAgainstMe(subject->GetID());
    }
    const unsigned known = context->GetStats()->GetOtherPlayerKnownWMDCount(subject->GetID());
    const int total = static_cast<int>(used * m_iUsedNukeValue + known * m_iBuiltNukeValue);
    const bool met = m_bBelowThreshold ? total < m_iTotalScoreThreshold : total > m_iTotalScoreThreshold;
    return met ? RequirementState::Met : RequirementState::NotMet;
}

// Linux XP2 RVA 0x2388660
void PlayerNukeLover::OnTurnStarted(const PlayerReference player) {
    const auto* context = Simulation::Requirements::RelationPlayer(GetContext());
    if (context && player && context->GetID() == player->GetID()) Invalidate();
}

// Linux XP2 RVA 0x2534f90
PlayerNukeLover::PlayerNukeLover() = default;

} // namespace GameEffects::Requirements
