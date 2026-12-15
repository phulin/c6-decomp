#include "GameCore/AI/DiplomaticTransition.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticStateAction.hpp"
#include "GameCore/Definition/DiplomaticStateTransition.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/AI/GlobalAi.hpp"

#include "Serialization/GameStream.hpp"

#include <algorithm>
#include <iterator>

namespace GameCore::AI {

// Linux XP2 RVA 0x2095400
DiplomaticTransition::DiplomaticTransition() = default;

// Linux XP2 RVA 0x20954f0
DiplomaticTransition::~DiplomaticTransition() = default;

// Linux XP2 RVA 0x2095530
void DiplomaticTransition::Initialize(int transitionIndex, const GameCore::AI::ActionList & actions) {
    const auto* row = Definitions::GetDiplomaticStateTransitionDefinitions().At(transitionIndex);
    m_transitionIndex = transitionIndex;
    m_nextState = row->GetTransitionState();
    const auto* next = row->GetTransitionStateReference();
    m_nextStateIndex = next->GetCollectionIndex();
    const auto bound = [](auto value, bool& present, int& threshold) {
        present = value.has_value();
        if (present) threshold = *value;
    };
    bound(row->GetRequireTransitionMax(), m_hasRequiredMax, m_requiredMax);
    bound(row->GetRequireTransitionMin(), m_hasRequiredMin, m_requiredMin);
    bound(row->GetAllowTransitionMax(), m_hasAllowedMax, m_allowedMax);
    bound(row->GetAllowTransitionMin(), m_hasAllowedMin, m_allowedMin);
    m_throttleTurns = row->GetThrottleTurns();
    m_conditionHash = row->GetAllowTransitionCheck() ? row->GetAllowTransitionCheckHash() : UINT32_MAX;
    m_transitionHash = row->GetOnTransitionAction() ? row->GetOnTransitionActionHash() : UINT32_MAX;
    Context::Globals::GetGame()->GetGlobalAi().GetDiplomaticSupport().SetupFunctions(*this);

    ActionList allowed;
    for (const auto* link : next->GetValidActions()) {
        if (link->GetDiplomaticActionReference() && link->IsAiAllowed() && !link->GetTransitionStateReference())
            allowed.push_back(static_cast<DiplomaticActions>(link->GetDiplomaticActionReference()->GetCollectionIndex()));
    }
    std::sort(allowed.begin(), allowed.end());
    m_transitionActions.clear();
    for (const auto* link : next->GetTransitionActionCollection()) {
        if (link)
            m_transitionActions.push_back(static_cast<DiplomaticActions>(link->GetDiplomaticActionReference()->GetCollectionIndex()));
    }
    m_actionsGained.clear();
    std::set_difference(allowed.begin(), allowed.end(), actions.begin(), actions.end(),
                        std::back_inserter(m_actionsGained));
    m_actionsLost.clear();
    std::set_difference(actions.begin(), actions.end(), allowed.begin(), allowed.end(),
                        std::back_inserter(m_actionsLost));
}

// Linux XP2 RVA 0x2095910
void DiplomaticTransition::Setup(const GameCore::AI::Diplomatic * ownerDiplomacy, GameCore::PlayerTypes opponent, GameCore::FixedPoint diploScore) {
    m_playerDiplomacy = ownerDiplomacy;
    m_opponentPlayer = opponent;
    m_currentScore = diploScore;
}

// Linux XP2 RVA 0x2095930
void DiplomaticTransition::EvaluateTransition() {
    m_transitionScore = 0;
    if (m_opponentPlayer == PlayerTypes{-1}) return;

    // Required Max and Min are inclusive crossing thresholds. Max takes priority.
    const int score = m_currentScore.AsInt();
    if (m_hasRequiredMax) m_mustTransition = score >= m_requiredMax;
    else if (m_hasRequiredMin) m_mustTransition = score <= m_requiredMin;
    else m_mustTransition = m_condition != nullptr;
    if (m_condition) {
        auto& game = Context::Globals::GetContext()->GetStream().game;
        const auto& owner = game.players.at(static_cast<unsigned>(m_playerDiplomacy->GetPlayerId()));
        const auto& other = game.players.at(static_cast<unsigned>(m_opponentPlayer));
        if (!(*m_condition)(owner, other)) {
            m_mustTransition = false;
            return;
        }
    }
    if (m_mustTransition || (m_hasAllowedMax && score > m_allowedMax) ||
        (m_hasAllowedMin && score < m_allowedMin)) return;

    for (auto action : m_actionsGained) {
        const auto value = m_playerDiplomacy->DealValue(action, m_opponentPlayer);
        if (FixedPoint{0} < value) m_transitionScore += value;
    }
    for (auto action : m_actionsLost) {
        const auto value = m_playerDiplomacy->DealValue(action, m_opponentPlayer);
        if (FixedPoint{0} < value) m_transitionScore += FixedPoint::FromRaw(-value.raw);
        // XP2 recomputes and credits the best transition action once per loss.
        FixedPoint best{0};
        for (auto candidate : m_transitionActions)
            best = std::max(best, m_playerDiplomacy->DealValue(candidate, m_opponentPlayer));
        m_transitionScore += best;
    }
}

// Linux XP2 RVA 0x2095bc0
bool DiplomaticTransition::RunTransitionScript() {
    if (!m_playerDiplomacy) return false;
    auto& game = Context::Globals::GetContext()->GetStream().game;
    auto& owner = game.players.at(static_cast<unsigned>(m_playerDiplomacy->GetPlayerId()));
    const auto& opponent = game.players.at(static_cast<unsigned>(m_opponentPlayer));
    if (!m_transition) return true;
    return owner.IsAI(game.config) && (*m_transition)(owner, opponent);
}

// Linux XP2 RVA 0x2096ee0
bool DiplomaticTransition::MustTransition() const { return m_mustTransition; }

// Linux XP2 RVA 0x2096ef0
int DiplomaticTransition::GetStateIndex() const { return m_nextStateIndex; }

// Linux XP2 RVA 0x2096f00
bool DiplomaticTransition::WantsTransition() const {
    return FixedPoint{0} < m_transitionScore;
}

// Linux XP2 RVA 0x2096f60
int DiplomaticTransition::GetTransitionIndex() const { return m_transitionIndex; }

// Linux XP2 RVA 0x2096f70
GameCore::FixedPoint DiplomaticTransition::TransitionScore() const {
    return m_transitionScore;
}

// Linux XP2 RVA 0x20985c0
GameCore::AI::DiplomaticTransition & DiplomaticTransition::operator=(const GameCore::AI::DiplomaticTransition &) = default;

// Linux XP2 RVA 0x2098770
DiplomaticTransition::DiplomaticTransition(const GameCore::AI::DiplomaticTransition &) = default;

} // namespace GameCore::AI
