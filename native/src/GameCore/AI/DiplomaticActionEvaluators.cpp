#include "GameCore/AI/DiplomaticActionEvaluators.hpp"
#include "GameCore/AI/DeclareFriendEvaluator.hpp"
#include "GameCore/AI/DeclareWarEvaluator.hpp"
#include "GameCore/AI/DefaultDiplomaticActionEvaluator.hpp"
#include "GameCore/AI/DefensivePactEvaluator.hpp"
#include "GameCore/AI/DemandTributeEvaluator.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/DiplomaticDelegationEvaluator.hpp"
#include "GameCore/AI/DiplomaticEmbassyEvaluator.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrantInfluenceEvaluator.hpp"
#include "GameCore/AI/JointWarEvaluator.hpp"
#include "GameCore/AI/KeepPromiseDontConvertEvaluator.hpp"
#include "GameCore/AI/KeepPromiseDontDigArtifactsEvaluator.hpp"
#include "GameCore/AI/KeepPromiseDontSettleTooNearEvaluator.hpp"
#include "GameCore/AI/KeepPromiseDontSpyEvaluator.hpp"
#include "GameCore/AI/MakeAllianceEvaluator.hpp"
#include "GameCore/AI/MinorCivWarEvaluator.hpp"
#include "GameCore/AI/OpenBordersEvaluator.hpp"
#include "GameCore/AI/ProposeAllianceEvaluator.hpp"
#include "GameCore/AI/ProposeDealEvaluator.hpp"
#include "GameCore/AI/ProposePeaceEvaluator.hpp"
#include "GameCore/AI/RequestAssistanceEvaluator.hpp"
#include "GameCore/AI/ResearchAgreementEvaluator.hpp"
#include "GameCore/AI/SurpriseWarEvaluator.hpp"
#include "GameCore/AI/ThirdPartyWarEvaluator.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticAction_XP1.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2084d70
DiplomaticActionEvaluators::DiplomaticActionEvaluators()
    : m_isInitialized(false) {}

// Linux XP2 RVA 0x20853e0
void DiplomaticActionEvaluators::Uninitialize() {
    m_isInitialized = false;
    // XP2 retains the cost callbacks until destruction.
    m_desirabilities.clear();
    m_isReadies.clear();
    m_prepareActions.clear();
    m_takeActions.clear();
    m_dealEvaluatorActions.clear();
    m_reevaluateForDeals.clear();
}

// Linux XP2 RVA 0x2085430
GameCore::FixedPoint DiplomaticActionEvaluators::Cost(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * c) const {
    const int i = static_cast<int>(action);
    if (i < 0 || i >= static_cast<int>(m_costs.size())) return FixedPoint{0};
    const auto evaluate = m_costs[i];
    if (!evaluate) return FixedPoint{0};
    auto value = evaluate(a, b, c);
    const auto preference = c->GetActionDesirability(action);
    if (preference == DiplomaticPreference::NEUTRAL) return value;
    const bool favored = preference == DiplomaticPreference::FAVORED;
    if (favored != (value < FixedPoint{0})) return FixedPoint{0};
    value *= FixedPoint{2};
    return value;
}

// Linux XP2 RVA 0x20855c0
GameCore::FixedPoint DiplomaticActionEvaluators::Desirability(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * c) const {
    const int i = static_cast<int>(action);
    if (i < 0 || i >= static_cast<int>(m_costs.size())) return FixedPoint{0};
    const auto evaluate = m_desirabilities[i];
    if (!evaluate) return FixedPoint{0};
    auto value = evaluate(a, b, c);
    const auto preference = c->GetActionDesirability(action);
    if (preference == DiplomaticPreference::NEUTRAL) return value;
    const bool favored = preference == DiplomaticPreference::FAVORED;
    if (favored != (FixedPoint{0} < value)) return FixedPoint{0};
    value *= FixedPoint{2};
    return value;
}

// Linux XP2 RVA 0x208e620
bool DiplomaticActionEvaluators::MustReevaluate(GameCore::AI::DiplomaticActions action) const {
    const int i = static_cast<int>(action);
    return i != -1 && i < static_cast<int>(m_reevaluateForDeals.size()) && m_reevaluateForDeals[i];
}

// Linux XP2 RVA 0x208e670
bool DiplomaticActionEvaluators::IsReady(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, bool isPrep) const {
    if (action == DiplomaticActions{-1} || static_cast<unsigned>(action) >= m_isReadies.size()) return false;
    const auto ready = m_isReadies[static_cast<unsigned>(action)];
    return ready ? ready(a, b, isPrep) : false;
}

// Linux XP2 RVA 0x208e6f0
void DiplomaticActionEvaluators::PrepareForAction(GameCore::AI::DiplomaticActions action, GameCore::Player::Instance & a, const GameCore::Player::Instance & b) {
    if (action == DiplomaticActions{-1} || static_cast<unsigned>(action) >= m_prepareActions.size()) return;
    const auto prepare = m_prepareActions[static_cast<unsigned>(action)];
    if (prepare) prepare(a, b);
}

// Linux XP2 RVA 0x208e750
void DiplomaticActionEvaluators::TakeAction(GameCore::AI::DiplomaticActions action, GameCore::Player::Instance & a, const GameCore::Player::Instance & b) {
    if (action == DiplomaticActions{-1} || static_cast<unsigned>(action) >= m_takeActions.size()) return;
    const auto take = m_takeActions[static_cast<unsigned>(action)];
    if (take) take(a, b);
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x2084e50
DiplomaticActionEvaluators::~DiplomaticActionEvaluators() = default;

} // namespace GameCore::AI
