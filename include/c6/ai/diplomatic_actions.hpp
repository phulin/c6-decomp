#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::ActionEvalVector
namespace GameCore::AI {
class ActionEvalVector : public Platform::Job {
public:
    // XP2 declaration 0x20756c0
    // XP2 declaration 0x208ec90
    virtual ~ActionEvalVector();  // virtual slot 0
    // XP2 declaration 0x20757a0
    GameCore::AI::ActionEvalVector & operator=(GameCore::AI::ActionEvalVector &&);
    // XP2 declaration 0x2086380
    ActionEvalVector();
    // XP2 declaration 0x20863d0
    void Initialize(int numPlayers);
    // XP2 declaration 0x206d4d0
    void Uninitialize();
    // XP2 declaration 0x20863e0
    virtual void Execute(const uint32 nThreadID);  // virtual slot 2
    // XP2 declaration 0x206da20
    bool IsReady() const;
    // XP2 declaration 0x20825a0
    void ResetTurn();
    // XP2 declaration 0x2084460
    AutoVariableString toString() const;
private:
    using DiploActionVector = Types::InlineVector<GameCore::AI::DiplomaticActionHandler, MAX_PLAYERS>;
    using iterator = Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64, 1, 0> >::iterator;
    using const_iterator = Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64, 1, 0> >::const_iterator;
public:
    // XP2 declaration 0x206d490
    GameCore::AI::ActionEvalVector::iterator begin();
    // No separate body
    GameCore::AI::ActionEvalVector::const_iterator begin() const;
    // XP2 declaration 0x206d4a0
    GameCore::AI::ActionEvalVector::iterator end();
    // No separate body
    GameCore::AI::ActionEvalVector::const_iterator end() const;
    // XP2 declaration 0x206da00
    GameCore::AI::DiplomaticActionHandler & operator[](int i);
    // XP2 declaration 0x206d980
    const GameCore::AI::DiplomaticActionHandler & operator[](int i) const;
private:
    GameCore::AI::ActionEvalVector::DiploActionVector m_actions;  // offset 0x28
    bool m_isUpdated;  // offset 0x2250
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DeclareFriendEvaluator
namespace GameCore::AI {
class DeclareFriendEvaluator {
public:
    // XP2 declaration 0x2086450
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2086640
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x20867d0
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool isPrepped);
    // XP2 declaration 0x2092f30
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x2086890
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2092f40
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DeclareWarEvaluator
namespace GameCore::AI {
class DeclareWarEvaluator {
public:
    // XP2 declaration 0x2092b70
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *, GameCore::WarTypes);
    // XP2 declaration 0x2086900
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::WarTypes warType);
    // XP2 declaration 0x2086ba0
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool isPrepped, GameCore::WarTypes warType);
    // XP2 declaration 0x2086c40
    static void PrepareAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2086d70
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, GameCore::WarTypes warType);
    // XP2 declaration 0x2092a30
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DefaultDiplomaticActionEvaluator
namespace GameCore::AI {
class DefaultDiplomaticActionEvaluator {
public:
    // XP2 declaration 0x2092340
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x2092360
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x2092370
    static bool IsReady(const GameCore::Player::Instance &, const GameCore::Player::Instance &, bool);
    // XP2 declaration 0x2092380
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x2092390
    static void TakeAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x20923a0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DefensivePactEvaluator
namespace GameCore::AI {
class DefensivePactEvaluator {
public:
    // XP2 declaration 0x2087d30
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2087dd0
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2087e70
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x20922d0
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x2087ec0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x20922e0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DemandTributeEvaluator
namespace GameCore::AI {
class DemandTributeEvaluator {
public:
    // XP2 declaration 0x2087ed0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2087f40
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x20880b0
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x2092290
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x2088100
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x20922a0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DenouncementEvaluator
namespace GameCore::AI {
class DenouncementEvaluator {
public:
    // No separate body
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x2088110
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2088120
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // No separate body
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x2088170
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // No separate body
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &, GameCore::AI::DealDirection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DiplomaticActionEvaluators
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
    // XP2 declaration 0x208e670
    bool IsReady(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, bool isPrep) const;
    // XP2 declaration 0x208e6f0
    void PrepareForAction(GameCore::AI::DiplomaticActions action, GameCore::Player::Instance & a, const GameCore::Player::Instance & b);
    // XP2 declaration 0x208e750
    void TakeAction(GameCore::AI::DiplomaticActions action, GameCore::Player::Instance & a, const GameCore::Player::Instance & b);
    // XP2 declaration 0x208e620
    bool MustReevaluate(GameCore::AI::DiplomaticActions action) const;
    // XP2 declaration 0x2085750
    GameCore::FixedPoint EvaluateDeal(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & extra, uint & secondExtra, GameCore::AI::DealDirection direction) const;
private:
    bool m_isInitialized;  // offset 0x0
    eastl::vector<std::__1::function<FixedPointT<8> (const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *)>, eastl::allocator> m_costs;  // offset 0x8
    eastl::vector<std::__1::function<FixedPointT<8> (const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *)>, eastl::allocator> m_desirabilities;  // offset 0x28
    eastl::vector<std::__1::function<bool (const GameCore::Player::Instance &, const GameCore::Player::Instance &, bool)>, eastl::allocator> m_isReadies;  // offset 0x48
    eastl::vector<std::__1::function<void (GameCore::Player::Instance &, const GameCore::Player::Instance &)>, eastl::allocator> m_prepareActions;  // offset 0x68
    eastl::vector<std::__1::function<void (GameCore::Player::Instance &, const GameCore::Player::Instance &)>, eastl::allocator> m_takeActions;  // offset 0x88
    eastl::vector<std::__1::function<FixedPointT<8> (const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, unsigned int &, GameCore::AI::DealDirection)>, eastl::allocator> m_dealEvaluatorActions;  // offset 0xa8
    eastl::vector<bool, eastl::allocator> m_reevaluateForDeals;  // offset 0xc8
    // XP2 declaration 0x208c880
    void Associate<GameCore::AI::DiplomaticEmbassyEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    // XP2 declaration 0x208c9a0
    void Associate<GameCore::AI::DemandTributeEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    // XP2 declaration 0x208cac0
    void Associate<GameCore::AI::OpenBordersEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    // XP2 declaration 0x208cbe0
    void Associate<GameCore::AI::DefensivePactEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    // XP2 declaration 0x208cd00
    void Associate<GameCore::AI::JointWarEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    // XP2 declaration 0x208ce20
    void Associate<GameCore::AI::ThirdPartyWarEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    // XP2 declaration 0x208cf40
    void Associate<GameCore::AI::ResearchAgreementEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    // XP2 declaration 0x208d060
    void Associate<GameCore::AI::RequestAssistanceEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    // XP2 declaration 0x208d180
    void Associate<GameCore::AI::DefaultDiplomaticActionEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    // XP2 declaration 0x208d4e0
    void Associate<GameCore::AI::ProposePeaceEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    // XP2 declaration 0x208d600
    void Associate<GameCore::AI::DiplomaticDelegationEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    // XP2 declaration 0x208d720
    void Associate<GameCore::AI::MakeAllianceEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    // XP2 declaration 0x208d840
    void Associate<GameCore::AI::DeclareFriendEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    // XP2 declaration 0x208d960
    void Associate<GameCore::AI::ProposeDealEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    // XP2 declaration 0x208dbb0
    void Associate<GameCore::AI::KeepPromiseDontSpyEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    // XP2 declaration 0x208dcd0
    void Associate<GameCore::AI::KeepPromiseDontConvertEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    // XP2 declaration 0x208ddf0
    void Associate<GameCore::AI::KeepPromiseDontDigArtifactsEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    // XP2 declaration 0x208df10
    void Associate<GameCore::AI::KeepPromiseDontSettleTooNearEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    // XP2 declaration 0x208e030
    void Associate<GameCore::AI::GrantInfluenceEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    // XP2 declaration 0x208e150
    void Associate<GameCore::AI::MinorCivWarEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    // XP2 declaration 0x208d2a0
    void AssociateWithWarType<GameCore::AI::SurpriseWarEvaluator>(GameCore::AI::DiplomaticActions ACTION, GameCore::WarTypes warType, bool reevaluateForDeals);
    // XP2 declaration 0x208d3c0
    void AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions ACTION, GameCore::WarTypes warType, bool reevaluateForDeals);
    // XP2 declaration 0x208da80
    void AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions ACTION, GameCore::AllianceTypes allianceType, bool reevaluateForDeals);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DiplomaticActionHandler
namespace GameCore::AI {
class DiplomaticActionHandler {
public:
    // XP2 declaration 0x2085820
    DiplomaticActionHandler();
    // XP2 declaration 0x20858b0
    ~DiplomaticActionHandler();
    // XP2 declaration 0x20858e0
    DiplomaticActionHandler(GameCore::AI::DiplomaticActionHandler && rhs);
    // XP2 declaration 0x2085990
    GameCore::AI::DiplomaticActionHandler & operator=(GameCore::AI::DiplomaticActionHandler && rhs);
    // XP2 declaration 0x20840e0
    void Initialize(GameCore::PlayerTypes owner, GameCore::PlayerTypes opponent);
    // XP2 declaration 0x206d990
    bool IsInitialized() const;
    // XP2 declaration 0x206de30
    GameCore::PlayerTypes GetOpponent() const;
    // XP2 declaration 0x2085ab0
    void Uninitialize();
    // XP2 declaration 0x2085ad0
    void Execute(const uint32 nThreadID);
    // XP2 declaration 0x2085cc0
    void ChangeDesirability(GameCore::AI::DiplomaticActions action, GameCore::FixedPoint value);
    // XP2 declaration 0x2085ec0
    void ChangeCost(GameCore::AI::DiplomaticActions action, GameCore::FixedPoint value);
    // XP2 declaration 0x20860c0
    GameCore::FixedPoint Desirability(GameCore::AI::DiplomaticActions action, int * dealInfo, uint * secondParam, GameCore::AI::DealDirection direction) const;
    // XP2 declaration 0x20861a0
    GameCore::FixedPoint Cost(GameCore::AI::DiplomaticActions action, int * dealInfo, uint * secondParam, GameCore::AI::DealDirection direction) const;
    // XP2 declaration 0x206f960
    void ClearAction(GameCore::AI::DiplomaticActions action);
    // XP2 declaration 0x2086280
    bool IsReady(GameCore::AI::DiplomaticActions action, bool isPrepped) const;
    // XP2 declaration 0x20862f0
    void PrepareForAction(GameCore::AI::DiplomaticActions action);
    // XP2 declaration 0x2086330
    void TakeAction(GameCore::AI::DiplomaticActions action);
    // XP2 declaration 0x208eb90
    GameCore::FixedPoint GetAllianceValue() const;
    // XP2 declaration 0x208e8f0
    GameCore::FixedPoint GetWarValue() const;
    // XP2 declaration 0x208e910
    GameCore::FixedPoint GetWarCost() const;
    // XP2 declaration 0x2084330
    AutoVariableString toString() const;
private:
    class DesirabilityEvaluator;
    bool m_isInitialized;  // offset 0x0
    GameCore::AI::DiplomaticActionEvaluators * m_evaluators;  // offset 0x8
    GameCore::PlayerTypes m_owner;  // offset 0x10
    GameCore::PlayerTypes m_opponent;  // offset 0x14
    GameCore::FixedPoint m_allianceValue;  // offset 0x18
    GameCore::FixedPoint m_warValue;  // offset 0x1c
    GameCore::FixedPoint m_warValuePenalties;  // offset 0x20
    eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator> m_desirabilityEvaluators;  // offset 0x28
    eastl::vector<FixedPointT<8>, eastl::allocator> m_desirability;  // offset 0x48
    eastl::vector<FixedPointT<8>, eastl::allocator> m_cost;  // offset 0x68
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator
namespace GameCore::AI {
class DiplomaticActionHandler::DesirabilityEvaluator {
public:
    GameCore::AI::DiplomaticActionHandler * m_parent;  // offset 0x0
    GameCore::AI::DiplomaticActions m_action;  // offset 0x8
    // XP2 declaration 0x2086370
    DesirabilityEvaluator();
    // XP2 declaration 0x2085aa0
    void Initialize(GameCore::AI::DiplomaticActionHandler * parent, GameCore::AI::DiplomaticActions action);
    // XP2 declaration 0x2085c00
    void Evaluate();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DiplomaticDelegationEvaluator
namespace GameCore::AI {
class DiplomaticDelegationEvaluator {
public:
    // XP2 declaration 0x20881d0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2088230
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2088390
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x2092ef0
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x20884e0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2092f00
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DiplomaticEmbassyEvaluator
namespace GameCore::AI {
class DiplomaticEmbassyEvaluator {
public:
    // XP2 declaration 0x20885b0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2088610
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2088770
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x2091d30
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x20888c0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2091d80
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantInfluenceEvaluator
namespace GameCore::AI {
class GrantInfluenceEvaluator {
public:
    // XP2 declaration 0x20935c0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x208bbc0
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x208be20
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x208be70
    static void PrepareAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x208be80
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x20935d0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::JointWarEvaluator
namespace GameCore::AI {
class JointWarEvaluator {
public:
    // XP2 declaration 0x2088990
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x20889a0
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2088bb0
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x20922f0
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x2088bc0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2088bd0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::KeepPromiseDontConvertEvaluator
namespace GameCore::AI {
class KeepPromiseDontConvertEvaluator {
public:
    // XP2 declaration 0x208bff0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2093530
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x208c090
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x2093540
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x208c0e0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2093550
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::KeepPromiseDontDigArtifactsEvaluator
namespace GameCore::AI {
class KeepPromiseDontDigArtifactsEvaluator {
public:
    // XP2 declaration 0x208c0f0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2093560
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x208c190
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x2093570
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x208c1e0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2093580
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::KeepPromiseDontSettleTooNearEvaluator
namespace GameCore::AI {
class KeepPromiseDontSettleTooNearEvaluator {
public:
    // XP2 declaration 0x208c1f0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2093590
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x208c290
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x20935a0
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x208c2e0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x20935b0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::KeepPromiseDontSpyEvaluator
namespace GameCore::AI {
class KeepPromiseDontSpyEvaluator {
public:
    // XP2 declaration 0x208bef0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2093500
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x208bf90
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x2093510
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x208bfe0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2093520
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::MakeAllianceEvaluator
namespace GameCore::AI {
class MakeAllianceEvaluator {
public:
    // XP2 declaration 0x2089720
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2089830
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2089940
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, bool);
    // XP2 declaration 0x2092f10
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x2089950
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2092f20
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::MinorCivWarEvaluator
namespace GameCore::AI {
class MinorCivWarEvaluator {
public:
    // XP2 declaration 0x20935e0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x208b430
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x208b740
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x208b7d0
    static void PrepareAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x208b800
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x20935f0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::OpenBordersEvaluator
namespace GameCore::AI {
class OpenBordersEvaluator {
public:
    // XP2 declaration 0x208a200
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x208a2a0
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x208a570
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x20922b0
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x208a580
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x20922c0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::ProposeAllianceEvaluator
namespace GameCore::AI {
class ProposeAllianceEvaluator {
public:
    // XP2 declaration 0x2089960
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::AllianceTypes allianceType);
    // XP2 declaration 0x2089ba0
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::AllianceTypes allianceType);
    // XP2 declaration 0x2089de0
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, bool, GameCore::AllianceTypes allianceType);
    // XP2 declaration 0x2093040
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x2089df0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, GameCore::AllianceTypes allianceType);
    // XP2 declaration 0x2093090
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::ProposeDealEvaluator
namespace GameCore::AI {
class ProposeDealEvaluator {
public:
    // XP2 declaration 0x2092f50
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x208a8b0
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x208ab70
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x2092f60
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x208ad70
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2092f70
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::ProposePeaceEvaluator
namespace GameCore::AI {
class ProposePeaceEvaluator {
public:
    // XP2 declaration 0x20877b0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x2087800
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2087810
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x2092ed0
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x20879d0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2092ee0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::RequestAssistanceEvaluator
namespace GameCore::AI {
class RequestAssistanceEvaluator {
public:
    // XP2 declaration 0x208b1d0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x208b2e0
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x208b3d0
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x2092320
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x208b420
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2092330
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::ResearchAgreementEvaluator
namespace GameCore::AI {
class ResearchAgreementEvaluator {
public:
    // XP2 declaration 0x208a590
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x208a630
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x208a6d0
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x2092310
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x208a6e0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x208a6f0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::SurpriseWarEvaluator
namespace GameCore::AI {
class SurpriseWarEvaluator {
public:
    // XP2 declaration 0x20925f0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *, GameCore::WarTypes warType);
    // XP2 declaration 0x208b840
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::WarTypes warType);
    // XP2 declaration 0x208b9c0
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool isPrepped, GameCore::WarTypes warType);
    // XP2 declaration 0x208ba50
    static void PrepareAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x208bb80
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, GameCore::WarTypes warType);
    // XP2 declaration 0x20924b0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::ThirdPartyWarEvaluator
namespace GameCore::AI {
class ThirdPartyWarEvaluator {
public:
    // XP2 declaration 0x20892a0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x20892b0
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x20893e0
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x2092300
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x20893f0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2089400
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};
}
#endif // XP2 scaffold
