#include "GameEffects/Requirements/PlayerNukeLover.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Manager.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2388290
const char * PlayerNukeLover::GetTypeName() { return "REQUIREMENT_PLAYER_NUKE_LOVER"; }

// Linux XP2 RVA 0x23882a0
void PlayerNukeLover::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23884c0
// Linux XP2 RVA 0x2388520
PlayerNukeLover::~PlayerNukeLover() {
    m_OnTurnStartedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2388660
void PlayerNukeLover::OnTurnStarted(const GameEffects::PlayerReference player) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == player->GetID()) Invalidate();
}

// Linux XP2 RVA 0x2388540
RequirementState PlayerNukeLover::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == subject->GetID()) return RequirementState::NotMet;
    unsigned used = 0;
    for (int id = 0; id < static_cast<int>(GameCore::PlayerTypes::MAX_PLAYERS); ++id) {
        const auto* victim = GameCore::Player::Manager::GetInstance().GetValidPlayer(
            static_cast<GameCore::PlayerTypes>(id));
        if (victim) used += victim->GetDiplomacy().NukesUsedAgainstMe(subject->GetID());
    }
    const unsigned known = context->GetStats().GetOtherPlayerKnownWMDCount(subject->GetID());
    const int total = static_cast<int>(used * m_iUsedNukeValue + known * m_iBuiltNukeValue);
    if (m_bBelowThreshold) {
        if (total < m_iTotalScoreThreshold) return RequirementState::Met;
    } else {
        if (total > m_iTotalScoreThreshold) return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
