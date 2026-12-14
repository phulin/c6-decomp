#pragma once

#include "XP2/Types.hpp"

#include "FixedPointT.hpp"
#include <EASTL/vector.h>
#include <functional>

namespace GameCore::AI {

class DiplomaticActionEvaluators {
public:
    // XP2 declaration 0x2084d70
    DiplomaticActionEvaluators();
    // XP2 declaration 0x2084e50
    ~DiplomaticActionEvaluators();
    // XP2 declaration 0x2084ea0
    void Initialize();
    // XP2 declaration 0x20853e0
    void Uninitialize();
    // XP2 declaration 0x2085430
    GameCore::FixedPoint Cost(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * c) const;
    // XP2 declaration 0x20855c0
    GameCore::FixedPoint Desirability(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * c) const;
    // XP2 declaration 0x2085750
    GameCore::FixedPoint EvaluateDeal(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & extra, unsigned int & secondExtra, GameCore::AI::DealDirection direction) const;
private:
    template<class Evaluator> void Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    template<class Evaluator> void AssociateWithWarType(GameCore::AI::DiplomaticActions ACTION, GameCore::WarTypes warType, bool reevaluateForDeals);
    template<class Evaluator> void AssociateWithAllianceType(GameCore::AI::DiplomaticActions ACTION, GameCore::AllianceTypes allianceType, bool reevaluateForDeals);
public:
    // XP2 declaration 0x208e620
    bool MustReevaluate(GameCore::AI::DiplomaticActions action) const;
    // XP2 declaration 0x208e670
    bool IsReady(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, bool isPrep) const;
    // XP2 declaration 0x208e6f0
    void PrepareForAction(GameCore::AI::DiplomaticActions action, GameCore::Player::Instance & a, const GameCore::Player::Instance & b);
    // XP2 declaration 0x208e750
    void TakeAction(GameCore::AI::DiplomaticActions action, GameCore::Player::Instance & a, const GameCore::Player::Instance & b);
private:
    bool m_isInitialized;  // 0x0
    eastl::vector<std::function<FixedPointT<8>(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *)>> m_costs;  // 0x8
    eastl::vector<std::function<FixedPointT<8>(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *)>> m_desirabilities;  // 0x28
    eastl::vector<std::function<bool(const GameCore::Player::Instance &, const GameCore::Player::Instance &, bool)>> m_isReadies;  // 0x48
    eastl::vector<std::function<void(GameCore::Player::Instance &, const GameCore::Player::Instance &)>> m_prepareActions;  // 0x68
    eastl::vector<std::function<void(GameCore::Player::Instance &, const GameCore::Player::Instance &)>> m_takeActions;  // 0x88
    eastl::vector<std::function<FixedPointT<8>(const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, unsigned int &, GameCore::AI::DealDirection)>> m_dealEvaluatorActions;  // 0xa8
    eastl::vector<bool> m_reevaluateForDeals;  // 0xc8
};

// XP2 declaration 0x208c880
template<> void DiplomaticActionEvaluators::Associate<GameCore::AI::DiplomaticEmbassyEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
// XP2 declaration 0x208c9a0
template<> void DiplomaticActionEvaluators::Associate<GameCore::AI::DemandTributeEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
// XP2 declaration 0x208cac0
template<> void DiplomaticActionEvaluators::Associate<GameCore::AI::OpenBordersEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
// XP2 declaration 0x208cbe0
template<> void DiplomaticActionEvaluators::Associate<GameCore::AI::DefensivePactEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
// XP2 declaration 0x208cd00
template<> void DiplomaticActionEvaluators::Associate<GameCore::AI::JointWarEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
// XP2 declaration 0x208ce20
template<> void DiplomaticActionEvaluators::Associate<GameCore::AI::ThirdPartyWarEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
// XP2 declaration 0x208cf40
template<> void DiplomaticActionEvaluators::Associate<GameCore::AI::ResearchAgreementEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
// XP2 declaration 0x208d060
template<> void DiplomaticActionEvaluators::Associate<GameCore::AI::RequestAssistanceEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
// XP2 declaration 0x208d180
template<> void DiplomaticActionEvaluators::Associate<GameCore::AI::DefaultDiplomaticActionEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
// XP2 declaration 0x208d2a0
template<> void DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::SurpriseWarEvaluator>(GameCore::AI::DiplomaticActions ACTION, GameCore::WarTypes warType, bool reevaluateForDeals);
// XP2 declaration 0x208d3c0
template<> void DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions ACTION, GameCore::WarTypes warType, bool reevaluateForDeals);
// XP2 declaration 0x208d4e0
template<> void DiplomaticActionEvaluators::Associate<GameCore::AI::ProposePeaceEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
// XP2 declaration 0x208d600
template<> void DiplomaticActionEvaluators::Associate<GameCore::AI::DiplomaticDelegationEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
// XP2 declaration 0x208d720
template<> void DiplomaticActionEvaluators::Associate<GameCore::AI::MakeAllianceEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
// XP2 declaration 0x208d840
template<> void DiplomaticActionEvaluators::Associate<GameCore::AI::DeclareFriendEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
// XP2 declaration 0x208d960
template<> void DiplomaticActionEvaluators::Associate<GameCore::AI::ProposeDealEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
// XP2 declaration 0x208da80
template<> void DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions ACTION, GameCore::AllianceTypes allianceType, bool reevaluateForDeals);
// XP2 declaration 0x208dbb0
template<> void DiplomaticActionEvaluators::Associate<GameCore::AI::KeepPromiseDontSpyEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
// XP2 declaration 0x208dcd0
template<> void DiplomaticActionEvaluators::Associate<GameCore::AI::KeepPromiseDontConvertEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
// XP2 declaration 0x208ddf0
template<> void DiplomaticActionEvaluators::Associate<GameCore::AI::KeepPromiseDontDigArtifactsEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
// XP2 declaration 0x208df10
template<> void DiplomaticActionEvaluators::Associate<GameCore::AI::KeepPromiseDontSettleTooNearEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
// XP2 declaration 0x208e030
template<> void DiplomaticActionEvaluators::Associate<GameCore::AI::GrantInfluenceEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
// XP2 declaration 0x208e150
template<> void DiplomaticActionEvaluators::Associate<GameCore::AI::MinorCivWarEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);

} // namespace GameCore::AI
