#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DeclareFriendEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DeclareWarEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DefaultDiplomaticActionEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DefensivePactEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DemandTributeEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticDelegationEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticEmbassyEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/GrantInfluenceEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/JointWarEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/KeepPromiseDontConvertEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/KeepPromiseDontDigArtifactsEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/KeepPromiseDontSettleTooNearEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/KeepPromiseDontSpyEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/MakeAllianceEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/MinorCivWarEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/OpenBordersEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ProposeAllianceEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ProposeDealEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ProposePeaceEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/RequestAssistanceEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ResearchAgreementEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/SurpriseWarEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ThirdPartyWarEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction_XP1.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "au/GameCore/AI/DiplomaticActionEvaluators.cpp.h"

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
    if (index > size || index < 0) return;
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
    if (index > size || index < 0) return;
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

// Linux XP2 RVA 0x208da80
template<class Evaluator>
void DiplomaticActionEvaluators::AssociateWithAllianceType(
    DiplomaticActions action, AllianceTypes allianceType, bool reevaluateForDeals) {
    const int index = static_cast<int>(action);
    const int size = static_cast<int>(m_desirabilities.size());
    if (index > size) return;
    if (index < 0 || allianceType == static_cast<AllianceTypes>(-1)) return;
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
        if (action != static_cast<DiplomaticActions>(-1)) {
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
        return static_cast<AllianceTypes>(-1);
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
    auto pFunc = m_costs[i];
    if (pFunc) {
        FixedPoint baseCost = pFunc(a, b, c);
        switch (c->GetActionDesirability(action)) {
        case DiplomaticPreference::FAVORED:
            baseCost = baseCost < 0 ? baseCost * 2 : 0;
            break;
        case DiplomaticPreference::DISFAVORED:
            baseCost = baseCost > 0 ? baseCost * 2 : 0;
            break;
        default:
            break;
        }
        return baseCost;
    }
    return FixedPoint{0};
}

// Linux XP2 RVA 0x20855c0
GameCore::FixedPoint DiplomaticActionEvaluators::Desirability(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * c) const {
    const int i = static_cast<int>(action);
    if (i < 0 || i >= static_cast<int>(m_costs.size())) return FixedPoint{0};
    auto pFunc = m_desirabilities[i];
    if (pFunc) {
        FixedPoint baseDesire = pFunc(a, b, c);
        switch (c->GetActionDesirability(action)) {
        case DiplomaticPreference::FAVORED:
            baseDesire = baseDesire > 0 ? baseDesire * 2 : 0;
            break;
        case DiplomaticPreference::DISFAVORED:
            baseDesire = baseDesire < 0 ? baseDesire * 2 : 0;
            break;
        default:
            break;
        }
        return baseDesire;
    }
    return FixedPoint{0};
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

} // namespace GameCore::AI

namespace GameCore::AI {
DiplomaticActionEvaluators::~DiplomaticActionEvaluators() = default;
}
