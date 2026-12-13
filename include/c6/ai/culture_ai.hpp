#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::CivicAnalysis
namespace GameCore::AI {
class CivicAnalysis {
public:
    // XP2 declaration 0x203c850
    GameCore::AI::CivicAnalysis & operator=(const GameCore::AI::CivicAnalysis &);
    // XP2 declaration 0x2047c60
    CivicAnalysis(const GameCore::AI::CivicAnalysis &);
    // XP2 declaration 0x202a7e0
    CivicAnalysis();
    // XP2 declaration 0x202a850
    ~CivicAnalysis();
    // XP2 declaration 0x20282c0
    void Initialize(GameCore::CivicTypes civic, const GameCore::Player::Instance * player);
    // XP2 declaration 0x202a870
    void Execute(const uint32 nThreadID);
    // XP2 declaration 0x202acd0
    void CalculateFullValue(const Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1, 0> > & civicAnalysis, bool isFavored);
    // XP2 declaration 0x2037960
    GameCore::CivicTypes GoalCivic() const;
    // No separate body
    bool IsFavored() const;
    // XP2 declaration 0x2037920
    bool IsOwned() const;
    // XP2 declaration 0x203b700
    bool HasBoost() const;
    // XP2 declaration 0x2037950
    GameCore::CivicTypes NextCivicNeeded() const;
    // XP2 declaration 0x2037930
    int TurnsNeeded() const;
    // XP2 declaration 0x2053150
    GameCore::FixedPoint SoloValue() const;
    // XP2 declaration 0x2037970
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x20379b0
    void Increase(GameCore::FixedPoint value);
    // XP2 declaration 0x202a400
    AutoVariableString toString() const;
private:
    static const int ALLOWED_DEPTH = 3;
    const GameCore::Player::Instance * m_player;  // offset 0x0
    GameCore::CivicTypes m_civic;  // offset 0x8
    bool m_isOwned;  // offset 0xc
    bool m_isFavored;  // offset 0xd
    bool m_hasBoost;  // offset 0xe
    bool m_isRepeatable;  // offset 0xf
    GameCore::FixedPoint m_soloValue;  // offset 0x10
    GameCore::FixedPoint m_fullValue;  // offset 0x14
    int m_turnsToUnlock;  // offset 0x18
    GameCore::CivicTypes m_nextCivicNeeded;  // offset 0x1c
    Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1, 0> > m_unlockedGovts;  // offset 0x20
    Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1, 0> > m_unlockedPolicies;  // offset 0x38
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CivicAnalyzer
namespace GameCore::AI {
class CivicAnalyzer : public Platform::Job {
public:
    // XP2 declaration 0x203bc20
    virtual ~CivicAnalyzer();  // virtual slot 0
    // XP2 declaration 0x202b490
    CivicAnalyzer();
    // XP2 declaration 0x202b4c0
    void Initialize(Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers);
    // XP2 declaration 0x202b4d0
    virtual void Execute(const uint32 nThreadID);  // virtual slot 2
    // XP2 declaration 0x2036270
    void ResetTurn();
    // No separate body
    void SetUpdated();
    // XP2 declaration 0x203bd60
    bool IsUpdated() const;
private:
    Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1, 0> > * m_analyzers;  // offset 0x28
    bool m_isUpdated;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CultureAi
namespace GameCore::AI {
class CultureAi {
public:
    // XP2 declaration 0x202bd40
    CultureAi();
    // XP2 declaration 0x202c820
    ~CultureAi();
    // XP2 declaration 0x202ce70
    void Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x20310b0
    void InitializePostLoad();
    // XP2 declaration 0x2031100
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x202cc00
    void Uninitialize();
    // XP2 declaration 0x202cf40
    GameCore::Player::Culture & GetCulture();
    // XP2 declaration 0x202cf60
    const GameCore::Player::Culture & GetCulture() const;
    // XP2 declaration 0x202cf80
    int EstimatedTimeToResearch(GameCore::CivicTypes civic) const;
    // XP2 declaration 0x202b230
    GameCore::FixedPoint CivicValue(GameCore::CivicTypes civic) const;
    // XP2 declaration 0x202d070
    void IncreasePriority(GameCore::CivicTypes civic, GameCore::FixedPoint amount);
    // XP2 declaration 0x203b850
    bool HasAnalyzedCivicTree() const;
    // XP2 declaration 0x1fe50e0
    bool HasAnalyzedPolicyTree() const;
    // XP2 declaration 0x202d110
    GameCore::FixedPoint GetValueOfPolicy(GameCore::PolicyTypes policy) const;
    // XP2 declaration 0x21d5580
    GameCore::FixedPoint GetValueOfGovt(GameCore::GovernmentTypes govt) const;
    // XP2 declaration 0x202d150
    int GetBestParkSpot() const;
    // XP2 declaration 0x202d180
    int GetBestParkTourism() const;
    // XP2 declaration 0x21d65a0
    bool HasNaturalist() const;
    // XP2 declaration 0x202ef80
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x202d1d0
    GameCore::FixedPoint GetGreatWorkValue(GameCore::GreatWorkListIndex gw, bool fromMe) const;
    // No separate body
    GameCore::FixedPoint PseudoYieldBonus(GameCore::PseudoYieldTypes) const;
    // XP2 declaration 0x21d5bc0
    GameCore::FixedPoint BestPolicyValue(GameCore::GovernmentSlotTypes slotType) const;
    // XP2 declaration 0x2036770
    const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetCivicAnalyzers() const;
    // XP2 declaration 0x2036760
    const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetGovernmentAnalyzers() const;
    // XP2 declaration 0x2036750
    const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetPolicyAnalyzers() const;
    // XP2 declaration 0x213d030
    const Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1, 0> > & GetRockBandDestinations() const;
    // XP2 declaration 0x202d250
    void VoteForWorldCongressResolution(GameCore::Congress::Manager & congress);
    // XP2 declaration 0x202de80
    void BidOnWorldCongressResolution(GameCore::Congress::Manager & congress);
    // XP2 declaration 0x202e530
    void ChooseWorldCongressResolutionOptions(GameCore::Congress::Manager & congress);
    // XP2 declaration 0x210e430
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & EditFavoredResolutions();
    // XP2 declaration 0x2036970
    bool IsResolutionFavored(GameCore::ResolutionTypes res) const;
    // XP2 declaration 0x2036990
    bool IsResolutionDisfavored(GameCore::ResolutionTypes res) const;
    // XP2 declaration 0x210e4c0
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & EditFavoredDiscussions();
    // XP2 declaration 0x2038e10
    bool IsDiscussionFavored(GameCore::DiscussionTypes res) const;
    // XP2 declaration 0x2038e30
    bool IsDiscussionDisfavored(GameCore::DiscussionTypes res) const;
    // XP2 declaration 0x202ecb0
    void GetBestCivicsToResearch(uint numCivics, GameCore::FixedPoint minScore, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & civics, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & scores) const;
private:
    // No separate body
    CultureAi(const GameCore::AI::CultureAi &);
    // No separate body
    GameCore::AI::CultureAi & operator=(const GameCore::AI::CultureAi &);
    // XP2 declaration 0x20292f0
    void InitArchive();
    // XP2 declaration 0x20293b0
    void InitializeLists();
    // XP2 declaration 0x2030810
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x20307c0
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
    // XP2 declaration 0x2031500
    void QueueNextCivic(GameCore::CivicTypes completedCivic);
    // XP2 declaration 0x20300c0
    void PurchaseAndSlotPolicies(GameCore::CivicTypes completedCivic);
    // XP2 declaration 0x2030df0
    void OnEmergencyStarts(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergency, int startingTurn);
    // XP2 declaration 0x2030f50
    void OnEmergencyEnds(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergency, int startingTurn);
    // XP2 declaration 0x2031270
    void LogPolicyScores();
    static const int AI_GOVERNMENT_POLICIES = -1141586331;
    FAutoArchiveClassContainer<GameCore::AI::CultureAi> m_syncArchive;  // offset 0x0
    GameCore::ParentPtr<GameCore::Player::Instance> m_player;  // offset 0x98
    GameCore::Message::Handle m_turnActivatedSignal;  // offset 0xa0
    GameCore::Message::Handle m_startTurnSignal;  // offset 0xb0
    GameCore::Message::Handle m_offTurnSignal;  // offset 0xc0
    GameCore::Message::Handle m_civicCompletedSignal;  // offset 0xd0
    GameCore::Message::Handle m_policySlotsChangedSignal;  // offset 0xe0
    GameCore::Message::Handle m_receivedContractSignal;  // offset 0xf0
    GameCore::Message::Handle m_worldCongressResolutionVote;  // offset 0x100
    GameCore::Message::Handle m_worldCongressResolutionBid;  // offset 0x110
    GameCore::Message::Handle m_worldCongressChooseOption;  // offset 0x120
    GameCore::Message::Handle m_emergencyStarted;  // offset 0x130
    GameCore::Message::Handle m_emergencyEnded;  // offset 0x140
    FAutoVariable<bool, GameCore::AI::CultureAi> m_doneOffTurn;  // offset 0x150
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::CultureAi> m_priority;  // offset 0x168
    FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_favoredCivics;  // offset 0x180
    FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_favoredPolicies;  // offset 0x1a8
    FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_favoredResolutions;  // offset 0x1d0
    FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_favoredDiscussions;  // offset 0x1f8
    FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_managedContracts;  // offset 0x220
    FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::CultureAi> m_boostManager;  // offset 0x248
    FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_congressPseudoYieldPreferences;  // offset 0x298
    FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_pseudoYieldPreferences;  // offset 0x2c0
    FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_bestSlotPolicyValues;  // offset 0x2e8
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::AI::CultureAi> m_nationalParkSpots;  // offset 0x310
    FAutoVariable<int, GameCore::AI::CultureAi> m_numNaturalists;  // offset 0x340
    FAutoVariable<bool, GameCore::AI::CultureAi> m_mustChangePolicies;  // offset 0x358
    FAutoVariable<GameCore::AI::CultureAi_GreatWorks, GameCore::AI::CultureAi> m_greatWorkManager;  // offset 0x370
    GameCore::AI::CivicAnalyzer m_threadedCivicAnalyzer;  // offset 0x400
    GameCore::AI::PolicyAnalyzer m_threadedPolicyAnalyzer;  // offset 0x438
    GameCore::AI::ResolutionAnalyzer m_threadedResolutionAnalyzer;  // offset 0x470
    GameCore::AI::RockBandAnalyzer m_threadedRockbandAnalyzer;  // offset 0x4a8
    bool m_changingGovernment;  // offset 0x4e0
    FAutoVariable<Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_civicAnalyzers;  // offset 0x4e8
    FAutoVariable<Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_policyAnalyzers;  // offset 0x510
    FAutoVariable<Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_resolutionAnalyzers;  // offset 0x538
    FAutoVariable<Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_rockbandAnalyzers;  // offset 0x560
    FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_govtValues;  // offset 0x588
    Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > m_civicModifiers;  // offset 0x5b0
    Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > m_governmentModifiers;  // offset 0x5c8
    Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > m_policyModifiers;  // offset 0x5e0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GreatWorkAnalyzer
namespace GameCore::AI {
class GreatWorkAnalyzer : public Platform::Job {
public:
    // XP2 declaration 0x203bca0
    virtual ~GreatWorkAnalyzer();  // virtual slot 0
    // XP2 declaration 0x202b520
    GreatWorkAnalyzer();
private:
    Types::Vector<GameCore::AI::GreatWorkCollectionAnalysis, Types::LinearAlloc::Default<1, 0> > * m_analyzers;  // offset 0x28
    bool m_isUpdated;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GreatWorkCollectionAnalysis
namespace GameCore::AI {
class GreatWorkCollectionAnalysis {
public:
    // XP2 declaration 0x203d0f0
    ~GreatWorkCollectionAnalysis();
    // XP2 declaration 0x203d2f0
    GreatWorkCollectionAnalysis(const GameCore::AI::GreatWorkCollectionAnalysis &);
    // XP2 declaration 0x203d3f0
    GreatWorkCollectionAnalysis(GameCore::AI::GreatWorkCollectionAnalysis &&);
    // XP2 declaration 0x202af40
    GreatWorkCollectionAnalysis();
    // XP2 declaration 0x202a540
    AutoVariableString toString() const;
private:
    GameCore::Player::CityID m_homeCity;  // offset 0x0
    GameCore::BuildingTypes m_building;  // offset 0x8
    GameCore::GreatWorkObjectTypes m_collectionType;  // offset 0xc
    bool m_collectionComplete;  // offset 0x10
    GameCore::Player::CityID m_moveToCity;  // offset 0x18
    GameCore::BuildingTypes m_moveToBuilding;  // offset 0x20
    GameCore::Player::CityID m_moveFromCity;  // offset 0x28
    GameCore::GreatWorkListIndex m_neededGreatWork;  // offset 0x30
    int m_destinationSlot;  // offset 0x34
    Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > m_ownedGreatWorks;  // offset 0x38
    Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1, 0> > m_greatWorksInBuilding;  // offset 0x50
    bool m_isInvalid;  // offset 0x68
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PolicyAnalysis
namespace GameCore::AI {
class PolicyAnalysis : public Platform::Job {
public:
    // XP2 declaration 0x203bc00
    virtual ~PolicyAnalysis();  // virtual slot 0
    // XP2 declaration 0x203cf00
    GameCore::AI::PolicyAnalysis & operator=(const GameCore::AI::PolicyAnalysis &);
    // XP2 declaration 0x2048f00
    PolicyAnalysis(GameCore::AI::PolicyAnalysis &&);
    // XP2 declaration 0x20525b0
    PolicyAnalysis(const GameCore::AI::PolicyAnalysis &);
    // XP2 declaration 0x202afb0
    PolicyAnalysis();
    // XP2 declaration 0x20379e0
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x2028880
    void Initialize(GameCore::PolicyTypes policy, const GameCore::Player::Instance * player);
    // XP2 declaration 0x202b010
    virtual void Execute(const uint32 threadId);  // virtual slot 2
    // XP2 declaration 0x203bbf0
    GameCore::PolicyTypes Policy() const;
    // XP2 declaration 0x203bd40
    GameCore::GovernmentSlotTypes SlotType() const;
    // XP2 declaration 0x202a5f0
    AutoVariableString toString() const;
private:
    GameCore::PolicyTypes m_policy;  // offset 0x28
    GameCore::GovernmentSlotTypes m_slotType;  // offset 0x2c
    bool m_darkAgePolicy;  // offset 0x30
    bool m_goldenAgePolicy;  // offset 0x31
    int m_minEraChronology;  // offset 0x34
    int m_maxEraChronology;  // offset 0x38
    const GameCore::Player::Instance * m_player;  // offset 0x40
    GameCore::FixedPoint m_value;  // offset 0x48
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PolicyAnalyzer
namespace GameCore::AI {
class PolicyAnalyzer : public Platform::Job {
public:
    // XP2 declaration 0x203bc40
    virtual ~PolicyAnalyzer();  // virtual slot 0
    // XP2 declaration 0x202b550
    PolicyAnalyzer();
    // XP2 declaration 0x202b580
    void Initialize(Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers);
    // XP2 declaration 0x202b590
    virtual void Execute(const uint32 nThreadID);  // virtual slot 2
    // XP2 declaration 0x2036280
    void ResetTurn();
    // No separate body
    void SetUpdated();
    // XP2 declaration 0x1fe7220
    bool IsUpdated() const;
private:
    Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1, 0> > * m_analyzers;  // offset 0x28
    bool m_isUpdated;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::ResolutionAnalysis
namespace GameCore::AI {
class ResolutionAnalysis {
public:
    // XP2 declaration 0x203d650
    GameCore::AI::ResolutionAnalysis & operator=(const GameCore::AI::ResolutionAnalysis &);
    // XP2 declaration 0x204a100
    ResolutionAnalysis(GameCore::AI::ResolutionAnalysis &&);
    // XP2 declaration 0x20526b0
    ResolutionAnalysis(const GameCore::AI::ResolutionAnalysis &);
    // XP2 declaration 0x202b270
    ResolutionAnalysis();
    // XP2 declaration 0x2037ab0
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x2037ad0
    int BestOption() const;
    // XP2 declaration 0x2028af0
    void Initialize(GameCore::ResolutionTypes resolution, const GameCore::Player::Instance * player);
    // XP2 declaration 0x202b2c0
    void Execute();
    // No separate body
    GameCore::ResolutionTypes Resolution() const;
    // XP2 declaration 0x202a6a0
    AutoVariableString toString() const;
private:
    GameCore::ResolutionTypes m_resolution;  // offset 0x0
    const GameCore::Player::Instance * m_player;  // offset 0x8
    GameCore::FixedPoint m_value;  // offset 0x10
    int m_bestOption;  // offset 0x14
    GameCore::FixedPoint m_optionOneValue;  // offset 0x18
    GameCore::FixedPoint m_optionTwoValue;  // offset 0x1c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::ResolutionAnalyzer
namespace GameCore::AI {
class ResolutionAnalyzer : public Platform::Job {
public:
    // XP2 declaration 0x203bc60
    virtual ~ResolutionAnalyzer();  // virtual slot 0
    // XP2 declaration 0x202b600
    ResolutionAnalyzer();
    // XP2 declaration 0x202b630
    void Initialize(Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers);
    // XP2 declaration 0x202b640
    virtual void Execute(const uint32 nThreadID);  // virtual slot 2
    // XP2 declaration 0x2036290
    void ResetTurn();
    // No separate body
    void SetUpdated();
    // No separate body
    bool IsUpdated() const;
private:
    Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1, 0> > * m_analyzers;  // offset 0x28
    bool m_isUpdated;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::RockBandAnalysis
namespace GameCore::AI {
class RockBandAnalysis {
public:
    // XP2 declaration 0x203dc10
    RockBandAnalysis(const GameCore::AI::RockBandAnalysis &);
    // XP2 declaration 0x203dce0
    RockBandAnalysis(GameCore::AI::RockBandAnalysis &&);
    // XP2 declaration 0x202b410
    RockBandAnalysis();
    // XP2 declaration 0x203f050
    GameCore::PlayerTypes Opponent() const;
    // XP2 declaration 0x203ef90
    GameCore::FixedPoint BaseValue() const;
    // XP2 declaration 0x203efb0
    GameCore::DistrictTypes District() const;
    // XP2 declaration 0x203eff0
    GameCore::ImprovementTypes Improvement() const;
    // XP2 declaration 0x203f020
    bool IsNationalPark() const;
    // XP2 declaration 0x203ef70
    GameCore::PlotCoord Location() const;
    // XP2 declaration 0x203f0a0
    GameCore::IDType & BestUnit();
    // XP2 declaration 0x213d040
    const GameCore::IDType & BestUnit() const;
    // XP2 declaration 0x202b440
    void Initialize(GameCore::PlayerTypes player, const GameCore::PlotCoord & plot, GameCore::FixedPoint baseValue, GameCore::DistrictTypes district, GameCore::ImprovementTypes improvement, bool isPark);
    // XP2 declaration 0x202a750
    AutoVariableString toString() const;
private:
    GameCore::PlayerTypes m_player;  // offset 0x0
    GameCore::FixedPoint m_baseValue;  // offset 0x4
    GameCore::DistrictTypes m_district;  // offset 0x8
    GameCore::ImprovementTypes m_improvement;  // offset 0xc
    bool m_nationalPark;  // offset 0x10
    GameCore::PlotCoord m_location;  // offset 0x14
    GameCore::IDType m_bestUnit;  // offset 0x1c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::RockBandAnalyzer
namespace GameCore::AI {
class RockBandAnalyzer : public Platform::Job {
public:
    // XP2 declaration 0x203bc80
    virtual ~RockBandAnalyzer();  // virtual slot 0
    // XP2 declaration 0x202b690
    RockBandAnalyzer();
    // XP2 declaration 0x202b6c0
    void Initialize(Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers, GameCore::PlayerTypes owner);
    // XP2 declaration 0x202b6d0
    virtual void Execute(const uint32 nThreadID);  // virtual slot 2
    // XP2 declaration 0x20362a0
    void ResetTurn();
    // No separate body
    void SetUpdated();
    // No separate body
    bool IsUpdated() const;
private:
    Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1, 0> > * m_analyzers;  // offset 0x28
    GameCore::PlayerTypes m_owner;  // offset 0x30
    bool m_isUpdated;  // offset 0x34
};
}
#endif // XP2 scaffold
