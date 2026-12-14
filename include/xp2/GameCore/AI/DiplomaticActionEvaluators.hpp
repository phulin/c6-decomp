#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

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
    // XP2 declaration 0x208c880
    // DWARF: void Associate<GameCore::AI::DiplomaticEmbassyEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    void Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::DiplomaticEmbassyEvaluator">);
    // XP2 declaration 0x208c9a0
    // DWARF: void Associate<GameCore::AI::DemandTributeEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    void Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::DemandTributeEvaluator">);
    // XP2 declaration 0x208cac0
    // DWARF: void Associate<GameCore::AI::OpenBordersEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    void Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::OpenBordersEvaluator">);
    // XP2 declaration 0x208cbe0
    // DWARF: void Associate<GameCore::AI::DefensivePactEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    void Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::DefensivePactEvaluator">);
    // XP2 declaration 0x208cd00
    // DWARF: void Associate<GameCore::AI::JointWarEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    void Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::JointWarEvaluator">);
    // XP2 declaration 0x208ce20
    // DWARF: void Associate<GameCore::AI::ThirdPartyWarEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    void Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::ThirdPartyWarEvaluator">);
    // XP2 declaration 0x208cf40
    // DWARF: void Associate<GameCore::AI::ResearchAgreementEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    void Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::ResearchAgreementEvaluator">);
    // XP2 declaration 0x208d060
    // DWARF: void Associate<GameCore::AI::RequestAssistanceEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    void Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::RequestAssistanceEvaluator">);
    // XP2 declaration 0x208d180
    // DWARF: void Associate<GameCore::AI::DefaultDiplomaticActionEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    void Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::DefaultDiplomaticActionEvaluator">);
    // XP2 declaration 0x208d2a0
    // DWARF: void AssociateWithWarType<GameCore::AI::SurpriseWarEvaluator>(GameCore::AI::DiplomaticActions ACTION, GameCore::WarTypes warType, bool reevaluateForDeals);
    void AssociateWithWarType(GameCore::AI::DiplomaticActions ACTION, GameCore::WarTypes warType, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::SurpriseWarEvaluator">);
    // XP2 declaration 0x208d3c0
    // DWARF: void AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions ACTION, GameCore::WarTypes warType, bool reevaluateForDeals);
    void AssociateWithWarType(GameCore::AI::DiplomaticActions ACTION, GameCore::WarTypes warType, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::DeclareWarEvaluator">);
    // XP2 declaration 0x208d4e0
    // DWARF: void Associate<GameCore::AI::ProposePeaceEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    void Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::ProposePeaceEvaluator">);
    // XP2 declaration 0x208d600
    // DWARF: void Associate<GameCore::AI::DiplomaticDelegationEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    void Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::DiplomaticDelegationEvaluator">);
    // XP2 declaration 0x208d720
    // DWARF: void Associate<GameCore::AI::MakeAllianceEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    void Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::MakeAllianceEvaluator">);
    // XP2 declaration 0x208d840
    // DWARF: void Associate<GameCore::AI::DeclareFriendEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    void Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::DeclareFriendEvaluator">);
    // XP2 declaration 0x208d960
    // DWARF: void Associate<GameCore::AI::ProposeDealEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    void Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::ProposeDealEvaluator">);
    // XP2 declaration 0x208da80
    // DWARF: void AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions ACTION, GameCore::AllianceTypes allianceType, bool reevaluateForDeals);
    void AssociateWithAllianceType(GameCore::AI::DiplomaticActions ACTION, GameCore::AllianceTypes allianceType, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::ProposeAllianceEvaluator">);
    // XP2 declaration 0x208dbb0
    // DWARF: void Associate<GameCore::AI::KeepPromiseDontSpyEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    void Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::KeepPromiseDontSpyEvaluator">);
    // XP2 declaration 0x208dcd0
    // DWARF: void Associate<GameCore::AI::KeepPromiseDontConvertEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    void Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::KeepPromiseDontConvertEvaluator">);
    // XP2 declaration 0x208ddf0
    // DWARF: void Associate<GameCore::AI::KeepPromiseDontDigArtifactsEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    void Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::KeepPromiseDontDigArtifactsEvaluator">);
    // XP2 declaration 0x208df10
    // DWARF: void Associate<GameCore::AI::KeepPromiseDontSettleTooNearEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    void Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::KeepPromiseDontSettleTooNearEvaluator">);
    // XP2 declaration 0x208e030
    // DWARF: void Associate<GameCore::AI::GrantInfluenceEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    void Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::GrantInfluenceEvaluator">);
    // XP2 declaration 0x208e150
    // DWARF: void Associate<GameCore::AI::MinorCivWarEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    void Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::MinorCivWarEvaluator">);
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
    xp2::Type<"eastl::vector<std::__1::function<FixedPointT<8> (const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *)>, eastl::allocator>"> m_costs;  // 0x8
    xp2::Type<"eastl::vector<std::__1::function<FixedPointT<8> (const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *)>, eastl::allocator>"> m_desirabilities;  // 0x28
    xp2::Type<"eastl::vector<std::__1::function<bool (const GameCore::Player::Instance &, const GameCore::Player::Instance &, bool)>, eastl::allocator>"> m_isReadies;  // 0x48
    xp2::Type<"eastl::vector<std::__1::function<void (GameCore::Player::Instance &, const GameCore::Player::Instance &)>, eastl::allocator>"> m_prepareActions;  // 0x68
    xp2::Type<"eastl::vector<std::__1::function<void (GameCore::Player::Instance &, const GameCore::Player::Instance &)>, eastl::allocator>"> m_takeActions;  // 0x88
    xp2::Type<"eastl::vector<std::__1::function<FixedPointT<8> (const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, unsigned int &, GameCore::AI::DealDirection)>, eastl::allocator>"> m_dealEvaluatorActions;  // 0xa8
    xp2::Type<"eastl::vector<bool, eastl::allocator>"> m_reevaluateForDeals;  // 0xc8
};

} // namespace xp2::GameCore::AI
