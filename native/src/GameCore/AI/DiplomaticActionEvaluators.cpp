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
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "FixedPointT.inl"

namespace GameCore::AI {

extern DiplomaticActions INDEX_DIPLOACTION_RESIDENT_EMBASSY;
extern DiplomaticActions INDEX_DIPLOACTION_DEMAND_TRIBUTE;
extern DiplomaticActions INDEX_DIPLOACTION_OPEN_BORDERS;
extern DiplomaticActions INDEX_DIPLOACTION_DEFENSIVE_PACT;
extern DiplomaticActions INDEX_DIPLOACTION_JOINT_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_THIRD_PARTY_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_RESEARCH_AGREEMENT;
extern DiplomaticActions INDEX_DIPLOACTION_REQUEST_ASSISTANCE;
extern DiplomaticActions INDEX_DIPLOACTION_DENOUNCE;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FORMAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_HOLY_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_MAKE_PEACE;
extern DiplomaticActions INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FRIENDSHIP;
extern DiplomaticActions INDEX_DIPLOACTION_PROPOSE_TRADE;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_RESEARCH;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_MILITARY;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_ECONOMIC;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_CULTURAL;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_RELIGIOUS;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_TEAMUP;
extern DiplomaticActions INDEX_DIPLOACTION_VIEW_TRADE;
extern DiplomaticActions INDEX_DIPLOACTION_VIEW_DEMAND;
extern DiplomaticActions INDEX_DIPLOACTION_USE_NUCLEAR_WEAPON;
extern DiplomaticActions INDEX_DIPLOACTION_LIBERATE_CITY;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR;
extern DiplomaticActions INDEX_DIPLOACTION_GRANT_INFLUENCE_TOKEN;
extern DiplomaticActions INDEX_DIPLOACTION_GIFT_UNIT;
extern DiplomaticActions INDEX_DIPLOACTION_MILITARY_REQUEST;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV;

// Linux XP2 RVA 0x2084d70
DiplomaticActionEvaluators::DiplomaticActionEvaluators()
    : m_isInitialized(false) {}

// Linux XP2 RVA 0x208c880 0x208c9a0 0x208cac0 0x208cbe0 0x208cd00 0x208ce20 0x208cf40 0x208d060 0x208d180 0x208d4e0 0x208d600 0x208d720 0x208d840 0x208d960 0x208dbb0 0x208dcd0 0x208ddf0 0x208df10 0x208e030 0x208e150
template<class Evaluator>
void DiplomaticActionEvaluators::Associate(DiplomaticActions action,
                                           bool reevaluateForDeals) {
    const int index = static_cast<int>(action);
    const int size = static_cast<int>(m_desirabilities.size());
    if (index < 0 || index > size) return;
    m_costs[index] = &Evaluator::Cost;
    m_desirabilities[index] = &Evaluator::Desirability;
    m_isReadies[index] = &Evaluator::IsReady;
    m_prepareActions[index] = &Evaluator::PrepareAction;
    m_takeActions[index] = &Evaluator::TakeAction;
    m_dealEvaluatorActions[index] = &Evaluator::EvaluateDeal;
    m_reevaluateForDeals[index] = reevaluateForDeals;
}

// Linux XP2 RVA 0x208d2a0 0x208d3c0
template<class Evaluator>
void DiplomaticActionEvaluators::AssociateWithWarType(
    DiplomaticActions action, WarTypes warType, bool reevaluateForDeals) {
    const int index = static_cast<int>(action);
    const int size = static_cast<int>(m_desirabilities.size());
    if (index < 0 || index > size) return;
    m_costs[index] = [warType](const Player::Instance & owner,
                               const Player::Instance & other,
                               const Diplomatic * diplomatic) {
        return Evaluator::Cost(owner, other, diplomatic, warType);
    };
    m_desirabilities[index] = [warType](const Player::Instance & owner,
                                        const Player::Instance & other,
                                        const Diplomatic * diplomatic) {
        return Evaluator::Desirability(owner, other, diplomatic, warType);
    };
    m_isReadies[index] = [warType](const Player::Instance & owner,
                                   const Player::Instance & other, bool isPrep) {
        return Evaluator::IsReady(owner, other, isPrep, warType);
    };
    m_prepareActions[index] = &Evaluator::PrepareAction;
    m_takeActions[index] = [warType](Player::Instance & owner,
                                     const Player::Instance & other) {
        Evaluator::TakeAction(owner, other, warType);
    };
    m_dealEvaluatorActions[index] = &Evaluator::EvaluateDeal;
    m_reevaluateForDeals[index] = reevaluateForDeals;
}

// Linux XP2 RVA 0x2089de0
bool ProposeAllianceEvaluator::IsReady(const Player::Instance &,
                                       const Player::Instance &,
                                       bool,
                                       AllianceTypes) {
    return false;
}

// Linux XP2 RVA 0x208da80
template<class Evaluator>
void DiplomaticActionEvaluators::AssociateWithAllianceType(
    DiplomaticActions action, AllianceTypes allianceType, bool reevaluateForDeals) {
    const int index = static_cast<int>(action);
    const int size = static_cast<int>(m_desirabilities.size());
    if (size < index) return;
    if (index < 0) return;
    if (allianceType == AllianceTypes{-1}) return;
    m_costs[index] = [allianceType](const Player::Instance & owner,
                                    const Player::Instance & other,
                                    const Diplomatic * diplomatic) {
        return Evaluator::Cost(owner, other, diplomatic, allianceType);
    };
    m_desirabilities[index] = [allianceType](const Player::Instance & owner,
                                             const Player::Instance & other,
                                             const Diplomatic * diplomatic) {
        return Evaluator::Desirability(owner, other, diplomatic, allianceType);
    };
    m_isReadies[index] = [allianceType](const Player::Instance & owner,
                                        const Player::Instance & other, bool isPrep) {
        return Evaluator::IsReady(owner, other, isPrep, allianceType);
    };
    m_prepareActions[index] = &Evaluator::PrepareAction;
    m_takeActions[index] = [allianceType](Player::Instance & owner,
                                          const Player::Instance & other) {
        Evaluator::TakeAction(owner, other, allianceType);
    };
    m_dealEvaluatorActions[index] = &Evaluator::EvaluateDeal;
    m_reevaluateForDeals[index] = reevaluateForDeals;
}

// Linux XP2 RVA 0x2084ea0
void DiplomaticActionEvaluators::Initialize() {
    m_isInitialized = true;
    const unsigned int actionCount =
        Definitions::GetDiplomaticActionDefinitions().GetCount();
    m_costs.resize(Definitions::GetDiplomaticActionDefinitions().GetCount());
    m_desirabilities.resize(Definitions::GetDiplomaticActionDefinitions().GetCount());
    m_isReadies.resize(Definitions::GetDiplomaticActionDefinitions().GetCount());
    m_prepareActions.resize(Definitions::GetDiplomaticActionDefinitions().GetCount());
    m_takeActions.resize(Definitions::GetDiplomaticActionDefinitions().GetCount());
    m_dealEvaluatorActions.resize(Definitions::GetDiplomaticActionDefinitions().GetCount());
    m_reevaluateForDeals.assign(
        Definitions::GetDiplomaticActionDefinitions().GetCount(), false);
    if (m_costs.size() != actionCount || m_reevaluateForDeals.size() != actionCount)
        return;

    const auto getAllianceType = [](DiplomaticActions action) {
        if (action != DiplomaticActions{-1}) {
            const auto * row = Definitions::GetDiplomaticActionDefinitions().At(
                static_cast<unsigned int>(action));
            if (row) {
                const auto * extension =
                    Definitions::GetDiplomaticAction_XP1Definitions().Find(
                        row->GetTypeHash());
                if (extension) {
                    const auto * alliance = extension->GetAllianceReference();
                    if (alliance)
                        return static_cast<AllianceTypes>(alliance->GetCollectionIndex());
                }
            }
        }
        return AllianceTypes{-1};
    };

    Associate<DiplomaticEmbassyEvaluator>(INDEX_DIPLOACTION_RESIDENT_EMBASSY, false);
    Associate<DemandTributeEvaluator>(INDEX_DIPLOACTION_DEMAND_TRIBUTE, false);
    Associate<OpenBordersEvaluator>(INDEX_DIPLOACTION_OPEN_BORDERS, false);
    Associate<DefensivePactEvaluator>(INDEX_DIPLOACTION_DEFENSIVE_PACT, false);
    Associate<JointWarEvaluator>(INDEX_DIPLOACTION_JOINT_WAR, true);
    Associate<ThirdPartyWarEvaluator>(INDEX_DIPLOACTION_THIRD_PARTY_WAR, true);
    Associate<ResearchAgreementEvaluator>(INDEX_DIPLOACTION_RESEARCH_AGREEMENT, true);
    Associate<RequestAssistanceEvaluator>(INDEX_DIPLOACTION_REQUEST_ASSISTANCE, false);
    Associate<DefaultDiplomaticActionEvaluator>(INDEX_DIPLOACTION_DENOUNCE, false);
    AssociateWithWarType<SurpriseWarEvaluator>(INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR,
                                               WarTypes::SURPRISE_WAR, false);
    AssociateWithWarType<DeclareWarEvaluator>(INDEX_DIPLOACTION_DECLARE_FORMAL_WAR,
                                              WarTypes::FORMAL_WAR, false);
    AssociateWithWarType<DeclareWarEvaluator>(INDEX_DIPLOACTION_DECLARE_HOLY_WAR,
                                              WarTypes::HOLY_WAR, false);
    AssociateWithWarType<DeclareWarEvaluator>(INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR,
                                              WarTypes::LIBERATION_WAR, false);
    AssociateWithWarType<DeclareWarEvaluator>(INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR,
                                              WarTypes::RECONQUEST_WAR, false);
    AssociateWithWarType<DeclareWarEvaluator>(INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR,
                                              WarTypes::PROTECTORATE_WAR, false);
    AssociateWithWarType<DeclareWarEvaluator>(INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR,
                                              WarTypes::COLONIAL_WAR, false);
    AssociateWithWarType<DeclareWarEvaluator>(INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR,
                                              WarTypes::TERRITORIAL_WAR, false);
    AssociateWithWarType<DeclareWarEvaluator>(INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR,
                                              WarTypes::GOLDEN_AGE_WAR, false);
    AssociateWithWarType<DeclareWarEvaluator>(
        INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION, WarTypes::WAR_OF_RETRIBUTION, false);
    AssociateWithWarType<DeclareWarEvaluator>(
        INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR, WarTypes::IDEOLOGICAL_WAR, false);
    Associate<ProposePeaceEvaluator>(INDEX_DIPLOACTION_MAKE_PEACE, false);
    Associate<DiplomaticDelegationEvaluator>(INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION,
                                             false);
    Associate<MakeAllianceEvaluator>(INDEX_DIPLOACTION_ALLIANCE, false);
    Associate<DeclareFriendEvaluator>(INDEX_DIPLOACTION_DECLARE_FRIENDSHIP, false);
    Associate<ProposeDealEvaluator>(INDEX_DIPLOACTION_PROPOSE_TRADE, false);
    AssociateWithAllianceType<ProposeAllianceEvaluator>(
        INDEX_DIPLOACTION_ALLIANCE_RESEARCH,
        getAllianceType(INDEX_DIPLOACTION_ALLIANCE_RESEARCH), false);
    AssociateWithAllianceType<ProposeAllianceEvaluator>(
        INDEX_DIPLOACTION_ALLIANCE_MILITARY,
        getAllianceType(INDEX_DIPLOACTION_ALLIANCE_MILITARY), false);
    AssociateWithAllianceType<ProposeAllianceEvaluator>(
        INDEX_DIPLOACTION_ALLIANCE_ECONOMIC,
        getAllianceType(INDEX_DIPLOACTION_ALLIANCE_ECONOMIC), false);
    AssociateWithAllianceType<ProposeAllianceEvaluator>(
        INDEX_DIPLOACTION_ALLIANCE_CULTURAL,
        getAllianceType(INDEX_DIPLOACTION_ALLIANCE_CULTURAL), false);
    AssociateWithAllianceType<ProposeAllianceEvaluator>(
        INDEX_DIPLOACTION_ALLIANCE_RELIGIOUS,
        getAllianceType(INDEX_DIPLOACTION_ALLIANCE_RELIGIOUS), false);
    AssociateWithAllianceType<ProposeAllianceEvaluator>(
        INDEX_DIPLOACTION_ALLIANCE_TEAMUP,
        getAllianceType(INDEX_DIPLOACTION_ALLIANCE_TEAMUP), false);
    Associate<DefaultDiplomaticActionEvaluator>(INDEX_DIPLOACTION_VIEW_TRADE, false);
    Associate<DefaultDiplomaticActionEvaluator>(INDEX_DIPLOACTION_VIEW_DEMAND, false);
    Associate<DefaultDiplomaticActionEvaluator>(INDEX_DIPLOACTION_USE_NUCLEAR_WEAPON, false);
    Associate<DefaultDiplomaticActionEvaluator>(INDEX_DIPLOACTION_LIBERATE_CITY, false);
    Associate<KeepPromiseDontSpyEvaluator>(INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY, false);
    Associate<KeepPromiseDontConvertEvaluator>(INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT,
                                               false);
    Associate<KeepPromiseDontDigArtifactsEvaluator>(
        INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS, false);
    Associate<KeepPromiseDontSettleTooNearEvaluator>(
        INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR, false);
    Associate<GrantInfluenceEvaluator>(INDEX_DIPLOACTION_GRANT_INFLUENCE_TOKEN, false);
    Associate<DefaultDiplomaticActionEvaluator>(INDEX_DIPLOACTION_GIFT_UNIT, false);
    Associate<DefaultDiplomaticActionEvaluator>(INDEX_DIPLOACTION_MILITARY_REQUEST, false);
    Associate<MinorCivWarEvaluator>(INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV, false);
}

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
    const auto pFunc = m_costs[i];
    if (!pFunc) return FixedPoint{0};
    FixedPoint baseCost = pFunc(a, b, c);
    const auto preference = c->GetActionDesirability(action);
    if (preference == DiplomaticPreference::DISFAVORED) {
        if (baseCost > FixedPoint{0}) return baseCost * FixedPoint{2};
        return FixedPoint{0};
    }
    if (preference == DiplomaticPreference::FAVORED) {
        if (baseCost < FixedPoint{0}) return baseCost * FixedPoint{2};
        return FixedPoint{0};
    }
    return baseCost;
}

// Linux XP2 RVA 0x20855c0
GameCore::FixedPoint DiplomaticActionEvaluators::Desirability(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * c) const {
    const int i = static_cast<int>(action);
    if (i < 0 || i >= static_cast<int>(m_costs.size())) return FixedPoint{0};
    const auto pFunc = m_desirabilities[i];
    if (!pFunc) return FixedPoint{0};
    FixedPoint baseDesire = pFunc(a, b, c);
    const auto preference = c->GetActionDesirability(action);
    if (preference == DiplomaticPreference::DISFAVORED) {
        if (baseDesire < FixedPoint{0}) return baseDesire * FixedPoint{2};
        return FixedPoint{0};
    }
    if (preference == DiplomaticPreference::FAVORED) {
        if (baseDesire > FixedPoint{0}) return baseDesire * FixedPoint{2};
        return FixedPoint{0};
    }
    return baseDesire;
}

// Linux XP2 RVA 0x2085750
GameCore::FixedPoint DiplomaticActionEvaluators::EvaluateDeal(
    GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a,
    const GameCore::Player::Instance & b, int & extra, uint & secondExtra,
    GameCore::AI::DealDirection direction) const {
    const int index = static_cast<int>(action);
    if (index < 0 || index >= static_cast<int>(m_costs.size()))
        return FixedPoint{0};
    const auto evaluate = m_dealEvaluatorActions[index];
    if (!evaluate) return FixedPoint{0};
    return m_dealEvaluatorActions[index](a, b, extra, secondExtra, direction);
}

// Linux XP2 RVA 0x208e620
bool DiplomaticActionEvaluators::MustReevaluate(GameCore::AI::DiplomaticActions action) const {
    const int i = static_cast<int>(action);
    return i != -1 && i < static_cast<int>(m_reevaluateForDeals.size()) && m_reevaluateForDeals[i];
}

// Linux XP2 RVA 0x208e670
bool DiplomaticActionEvaluators::IsReady(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, bool isPrep) const {
    if (action == DiplomaticActions{-1}) return false;
    const auto ready = m_isReadies[static_cast<unsigned>(action)];
    return ready ? ready(a, b, isPrep) : false;
}

// Linux XP2 RVA 0x208e6f0
void DiplomaticActionEvaluators::PrepareForAction(GameCore::AI::DiplomaticActions action, GameCore::Player::Instance & a, const GameCore::Player::Instance & b) {
    if (action == DiplomaticActions{-1}) return;
    const auto prepare = m_prepareActions[static_cast<unsigned>(action)];
    if (prepare) prepare(a, b);
}

// Linux XP2 RVA 0x208e750
void DiplomaticActionEvaluators::TakeAction(GameCore::AI::DiplomaticActions action, GameCore::Player::Instance & a, const GameCore::Player::Instance & b) {
    if (action == DiplomaticActions{-1}) return;
    const auto take = m_takeActions[static_cast<unsigned>(action)];
    if (take) take(a, b);
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x2084e50
DiplomaticActionEvaluators::~DiplomaticActionEvaluators() = default;

} // namespace GameCore::AI
